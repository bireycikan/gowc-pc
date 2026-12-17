use std::fmt;
use std::fs;
use std::io::{self, Cursor};
use std::path::{Path, PathBuf};
use std::process::Command;

use windows_sys::Win32::Security::Cryptography::{BCRYPT_SHA256_ALG_HANDLE, BCryptHash};
use windows_sys::Win32::UI::WindowsAndMessaging::AllowSetForegroundWindow;

use crate::net;
use crate::settings::{GAME_FILE, SETTINGS_FILE};

pub const RELEASES: &str = "https://api.github.com/repos/bireycikan/gowc-pc/releases/latest";
pub const URL_VARIABLE: &str = "GOWC_UPDATE_URL";
pub const LAUNCHER: &str = "gowc-launcher.exe";
pub const UPDATED: &str = "--updated";
const STAGING: &str = "update";
const OLD_SUFFIX: &str = ".update-old";
const REQUIRED: [&str; 2] = [LAUNCHER, "gamesel.exe"];
const KEPT: [&str; 2] = [GAME_FILE, SETTINGS_FILE];

#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub struct Version(u32, u32, u32);

impl Version {
    pub fn parse(text: &str) -> Option<Version> {
        let mut parts = text.trim().trim_start_matches(['v', 'V']).split('.').map(|part| part.parse::<u32>().ok());
        let version = Version(parts.next()??, parts.next()??, parts.next()??);
        parts.next().is_none().then_some(version)
    }

    pub fn current() -> Version {
        Version::parse(env!("CARGO_PKG_VERSION")).unwrap_or(Version(0, 0, 0))
    }
}

impl fmt::Display for Version {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{}.{}.{}", self.0, self.1, self.2)
    }
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Release {
    pub version: Version,
    pub page: String,
    pub notes: String,
    pub asset: String,
    pub download: String,
    pub sha256: String,
}

impl Release {
    pub fn is_newer(&self) -> bool {
        self.version > Version::current()
    }
}

pub fn package_name(version: Version) -> String {
    format!("gowc-pc-{version}-windows-x64.zip")
}

pub fn parse_release(json: &[u8]) -> Result<Release, String> {
    let value: serde_json::Value =
        serde_json::from_slice(json).map_err(|error| format!("GitHub's answer cannot be read: {error}"))?;
    let text = |key: &str| value.get(key).and_then(serde_json::Value::as_str).unwrap_or_default().to_string();
    let tag = text("tag_name");
    let version = Version::parse(&tag).ok_or_else(|| format!("the latest release has no version number ({tag:?})"))?;
    let asset = package_name(version);
    let found = value
        .get("assets")
        .and_then(serde_json::Value::as_array)
        .and_then(|assets| {
            assets.iter().find(|item| item.get("name").and_then(serde_json::Value::as_str) == Some(asset.as_str()))
        })
        .ok_or_else(|| format!("version {version} has no {asset}"))?;
    let field = |key: &str| found.get(key).and_then(serde_json::Value::as_str).unwrap_or_default().to_string();
    let download = field("browser_download_url");
    if net::parse_url(&download).is_none() {
        return Err(format!("{asset} has no download address"));
    }
    let digest = field("digest");
    let sha256 = digest.strip_prefix("sha256:").unwrap_or_default().to_ascii_lowercase();
    if sha256.len() != 64 || !sha256.bytes().all(|byte| byte.is_ascii_hexdigit()) {
        return Err(format!("GitHub gives no SHA-256 for {asset}, so it cannot be checked"));
    }
    Ok(Release { version, page: text("html_url"), notes: text("body"), asset, download, sha256 })
}

pub fn release_url() -> String {
    std::env::var(URL_VARIABLE).ok().filter(|url| !url.is_empty()).unwrap_or_else(|| RELEASES.to_string())
}

pub fn latest() -> Result<Release, String> {
    let json = net::get(&release_url(), "application/vnd.github+json", |_, _| {})
        .map_err(|error| format!("The update check failed: {error}"))?;
    parse_release(&json)
}

pub fn sha256(bytes: &[u8]) -> io::Result<String> {
    let mut digest = [0u8; 32];
    let status = unsafe {
        BCryptHash(
            BCRYPT_SHA256_ALG_HANDLE,
            std::ptr::null(),
            0,
            bytes.as_ptr(),
            u32::try_from(bytes.len()).map_err(|_| io::Error::other("the download is too large"))?,
            digest.as_mut_ptr(),
            digest.len() as u32,
        )
    };
    if status != 0 {
        return Err(io::Error::other(format!("SHA-256 failed with status {status:#x}")));
    }
    Ok(digest.iter().map(|byte| format!("{byte:02x}")).collect())
}

fn plain_file_name(name: &str) -> bool {
    !name.is_empty()
        && !name.starts_with('.')
        && !name.contains(['/', '\\', ':'])
        && !KEPT.iter().any(|kept| kept.eq_ignore_ascii_case(name))
        && !name.to_ascii_lowercase().ends_with(OLD_SUFFIX)
}

pub fn unpack(zip: &[u8], into: &Path) -> io::Result<Vec<String>> {
    let mut archive = zip::ZipArchive::new(Cursor::new(zip)).map_err(io::Error::other)?;
    fs::create_dir_all(into)?;
    let mut names = Vec::new();
    for index in 0..archive.len() {
        let mut entry = archive.by_index(index).map_err(io::Error::other)?;
        let name = entry.name().map_err(io::Error::other)?.to_string();
        if entry.is_dir() || !plain_file_name(&name) {
            return Err(io::Error::new(
                io::ErrorKind::InvalidData,
                format!("the package holds an unexpected {name:?}"),
            ));
        }
        let mut file = fs::File::create(into.join(&name))?;
        io::copy(&mut entry, &mut file)?;
        names.push(name);
    }
    for required in REQUIRED {
        if !names.iter().any(|name| name.eq_ignore_ascii_case(required)) {
            return Err(io::Error::new(io::ErrorKind::InvalidData, format!("the package has no {required}")));
        }
    }
    Ok(names)
}

fn old_path(folder: &Path, name: &str) -> PathBuf {
    folder.join(format!("{name}{OLD_SUFFIX}"))
}

fn roll_back(folder: &Path, moved: &[(String, bool)]) {
    for (name, had) in moved.iter().rev() {
        let target = folder.join(name);
        let _ = fs::remove_file(&target);
        if *had {
            let _ = fs::rename(old_path(folder, name), &target);
        }
    }
}

pub fn install(folder: &Path, from: &Path, names: &[String]) -> io::Result<()> {
    let mut moved: Vec<(String, bool)> = Vec::new();
    for name in names {
        let target = folder.join(name);
        let old = old_path(folder, name);
        let step = (|| {
            if old.exists() {
                fs::remove_file(&old)?;
            }
            let had = target.exists();
            if had {
                fs::rename(&target, &old)?;
            }
            if let Err(error) = fs::rename(from.join(name), &target) {
                if had {
                    let _ = fs::rename(&old, &target);
                }
                return Err(error);
            }
            Ok(had)
        })();
        match step {
            Ok(had) => moved.push((name.clone(), had)),
            Err(error) => {
                roll_back(folder, &moved);
                return Err(io::Error::new(error.kind(), format!("{name} cannot be replaced: {error}")));
            }
        }
    }
    Ok(())
}

pub fn clean(folder: &Path) {
    let _ = fs::remove_dir_all(folder.join(STAGING));
    let Ok(entries) = fs::read_dir(folder) else { return };
    for entry in entries.flatten() {
        if entry.file_name().to_string_lossy().to_ascii_lowercase().ends_with(OLD_SUFFIX) {
            let _ = fs::remove_file(entry.path());
        }
    }
}

#[derive(Debug, Clone, PartialEq)]
pub enum Progress {
    Downloading { done: u64, total: Option<u64> },
    Installing,
    Installed(Version),
    Failed(String),
}

pub fn download_and_install(folder: &Path, release: &Release, mut report: impl FnMut(Progress)) -> Result<(), String> {
    let staging = folder.join(STAGING);
    let _ = fs::remove_dir_all(&staging);
    let mut last = 0u64;
    let zip = net::get(&release.download, "application/octet-stream", |done, total| {
        if done - last >= 256 * 1024 || Some(done) == total {
            last = done;
            report(Progress::Downloading { done, total });
        }
    })
    .map_err(|error| format!("{} cannot be downloaded: {error}", release.asset))?;
    let digest = sha256(&zip).map_err(|error| error.to_string())?;
    if digest != release.sha256 {
        return Err(format!("{} does not match GitHub's SHA-256; nothing was changed", release.asset));
    }
    report(Progress::Installing);
    let unpacked = staging.join("files");
    let result = unpack(&zip, &unpacked)
        .and_then(|names| install(folder, &unpacked, &names))
        .map_err(|error| format!("The update cannot be installed: {error}; nothing was changed"));
    let _ = fs::remove_dir_all(&staging);
    result
}

pub fn restart(folder: &Path) -> io::Result<()> {
    let launcher = Command::new(folder.join(LAUNCHER)).arg(UPDATED).current_dir(folder).spawn()?;
    unsafe {
        AllowSetForegroundWindow(launcher.id());
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Write;

    fn scratch(name: &str) -> PathBuf {
        let folder = std::env::temp_dir().join(format!("gowc-update-{name}-{}", std::process::id()));
        let _ = fs::remove_dir_all(&folder);
        fs::create_dir_all(&folder).unwrap();
        folder
    }

    fn zip_of(files: &[(&str, &[u8])]) -> Vec<u8> {
        let mut writer = zip::ZipWriter::new(Cursor::new(Vec::new()));
        let options = zip::write::SimpleFileOptions::default().compression_method(zip::CompressionMethod::Deflated);
        for (name, bytes) in files {
            writer.start_file(*name, options).unwrap();
            writer.write_all(bytes).unwrap();
        }
        writer.finish().unwrap().into_inner()
    }

    fn release_json(tag: &str, digest: &str) -> String {
        format!(
            r#"{{"tag_name":"{tag}","html_url":"https://github.com/r/releases/tag/{tag}","body":"Notes",
               "assets":[{{"name":"other.zip","browser_download_url":"https://x/other.zip","digest":"sha256:00"}},
                         {{"name":"gowc-pc-{v}-windows-x64.zip","browser_download_url":"https://x/p.zip",
                           "digest":"{digest}"}}]}}"#,
            v = tag.trim_start_matches('v')
        )
    }

    #[test]
    fn versions_compare_by_number() {
        assert!(Version::parse("v0.1.10") > Version::parse("0.1.9"));
        assert!(Version::parse("1.0.0") > Version::parse("v0.99.99"));
        assert_eq!(Version::parse("v0.1"), None);
        assert_eq!(Version::parse("0.1.2.3"), None);
        assert_eq!(Version::parse("0.1.x"), None);
        assert_eq!(Version::current().to_string(), env!("CARGO_PKG_VERSION"));
    }

    #[test]
    fn reads_the_latest_release() {
        let digest = format!("sha256:{}", "AB".repeat(32));
        let release = parse_release(release_json("v9.8.7", &digest).as_bytes()).unwrap();
        assert_eq!(release.version, Version(9, 8, 7));
        assert_eq!(release.asset, "gowc-pc-9.8.7-windows-x64.zip");
        assert_eq!(release.download, "https://x/p.zip");
        assert_eq!(release.sha256, "ab".repeat(32));
        assert_eq!(release.notes, "Notes");
        assert!(release.is_newer());
    }

    #[test]
    fn a_release_without_a_digest_is_refused() {
        let error = parse_release(release_json("v9.8.7", "").as_bytes()).unwrap_err();
        assert!(error.contains("SHA-256"));
        let error = parse_release(release_json("nightly", "").as_bytes()).unwrap_err();
        assert!(error.contains("version number"));
        assert!(parse_release(b"not json").is_err());
    }

    #[test]
    fn hashes_with_sha256() {
        assert_eq!(sha256(b"abc").unwrap(), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    }

    #[test]
    fn unpacks_only_plain_files_with_the_launcher_and_the_game() {
        let folder = scratch("unpack");
        let good = zip_of(&[(LAUNCHER, b"new launcher"), ("gamesel.exe", b"new game"), ("LICENSE", b"MIT")]);
        let names = unpack(&good, &folder.join("a")).unwrap();
        assert_eq!(names, [LAUNCHER, "gamesel.exe", "LICENSE"]);
        assert_eq!(fs::read(folder.join("a").join("gamesel.exe")).unwrap(), b"new game");
        for bad in ["../gamesel.exe", "sub/gow1.exe", "gowc.ini", "SETTINGS.INI", "C:x.exe", "gow1.exe.update-old"] {
            let zip = zip_of(&[(LAUNCHER, b"l"), ("gamesel.exe", b"g"), (bad, b"x")]);
            assert!(unpack(&zip, &folder.join("b")).is_err(), "{bad} was unpacked");
        }
        assert!(unpack(&zip_of(&[(LAUNCHER, b"l")]), &folder.join("c")).is_err());
        fs::remove_dir_all(&folder).unwrap();
    }

    #[test]
    fn installs_next_to_the_player_files_and_cleans_up() {
        let folder = scratch("install");
        fs::write(folder.join(LAUNCHER), b"old launcher").unwrap();
        fs::write(folder.join(GAME_FILE), b"disc=D:\\gow.iso").unwrap();
        fs::create_dir_all(folder.join("userdata")).unwrap();
        fs::write(folder.join("userdata").join("save.dat"), b"save").unwrap();
        let from = folder.join("new");
        fs::create_dir_all(&from).unwrap();
        fs::write(from.join(LAUNCHER), b"new launcher").unwrap();
        fs::write(from.join("gamesel.exe"), b"new game").unwrap();
        install(&folder, &from, &[LAUNCHER.to_string(), "gamesel.exe".to_string()]).unwrap();
        assert_eq!(fs::read(folder.join(LAUNCHER)).unwrap(), b"new launcher");
        assert_eq!(fs::read(folder.join("gamesel.exe")).unwrap(), b"new game");
        assert_eq!(fs::read(old_path(&folder, LAUNCHER)).unwrap(), b"old launcher");
        assert_eq!(fs::read(folder.join(GAME_FILE)).unwrap(), b"disc=D:\\gow.iso");
        clean(&folder);
        assert!(!old_path(&folder, LAUNCHER).exists());
        assert_eq!(fs::read(folder.join("userdata").join("save.dat")).unwrap(), b"save");
        assert!(folder.join(GAME_FILE).exists());
        fs::remove_dir_all(&folder).unwrap();
    }

    #[test]
    fn a_failed_install_puts_everything_back() {
        let folder = scratch("rollback");
        fs::write(folder.join(LAUNCHER), b"old launcher").unwrap();
        fs::write(folder.join("gamesel.exe"), b"old game").unwrap();
        let from = folder.join("new");
        fs::create_dir_all(&from).unwrap();
        fs::write(from.join(LAUNCHER), b"new launcher").unwrap();
        let names = [LAUNCHER.to_string(), "gamesel.exe".to_string()];
        assert!(install(&folder, &from, &names).is_err());
        assert_eq!(fs::read(folder.join(LAUNCHER)).unwrap(), b"old launcher");
        assert_eq!(fs::read(folder.join("gamesel.exe")).unwrap(), b"old game");
        assert!(!old_path(&folder, LAUNCHER).exists());
        assert!(!old_path(&folder, "gamesel.exe").exists());
        fs::remove_dir_all(&folder).unwrap();
    }

    #[test]
    fn replaces_a_running_program() {
        let folder = scratch("running");
        let exe = folder.join("busy.exe");
        fs::copy(std::env::var_os("ComSpec").map(PathBuf::from).unwrap(), &exe).unwrap();
        let mut child = Command::new(&exe).args(["/c", "ping -n 3 127.0.0.1 >nul"]).spawn().unwrap();
        let from = folder.join("new");
        fs::create_dir_all(&from).unwrap();
        fs::write(from.join("busy.exe"), b"new").unwrap();
        install(&folder, &from, &["busy.exe".to_string()]).unwrap();
        assert_eq!(fs::read(&exe).unwrap(), b"new");
        let _ = child.wait();
        clean(&folder);
        assert!(!old_path(&folder, "busy.exe").exists());
        fs::remove_dir_all(&folder).unwrap();
    }
}
