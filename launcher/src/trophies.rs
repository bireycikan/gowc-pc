use std::collections::HashMap;
use std::fmt;
use std::fs;
use std::io;
use std::path::Path;

use windows_sys::Win32::Foundation::{FILETIME, SYSTEMTIME};
use windows_sys::Win32::System::Time::{FileTimeToSystemTime, SystemTimeToTzSpecificLocalTime};

const TRP_MAGIC: u32 = 0xdca2_4d00;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Grade {
    Platinum,
    Gold,
    Silver,
    Bronze,
}

impl Grade {
    fn from_ttype(ttype: &str) -> Grade {
        match ttype.chars().next().map(|c| c.to_ascii_uppercase()) {
            Some('P') => Grade::Platinum,
            Some('G') => Grade::Gold,
            Some('S') => Grade::Silver,
            _ => Grade::Bronze,
        }
    }
}

impl fmt::Display for Grade {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(match self {
            Grade::Platinum => "Platinum",
            Grade::Gold => "Gold",
            Grade::Silver => "Silver",
            Grade::Bronze => "Bronze",
        })
    }
}

#[derive(Debug, Clone)]
pub struct Trophy {
    pub id: u32,
    pub grade: Grade,
    pub hidden: bool,
    pub name: String,
    pub detail: String,
    pub icon: Option<Vec<u8>>,
}

#[derive(Debug, Clone)]
pub struct Set {
    pub comm: String,
    pub title: String,
    pub icon: Option<Vec<u8>>,
    pub trophies: Vec<Trophy>,
}

fn invalid(message: &str) -> io::Error {
    io::Error::new(io::ErrorKind::InvalidData, message.to_string())
}

fn be32(bytes: &[u8], at: usize) -> Option<u32> {
    Some(u32::from_be_bytes(bytes.get(at..at + 4)?.try_into().ok()?))
}

fn be64(bytes: &[u8], at: usize) -> Option<u64> {
    Some(u64::from_be_bytes(bytes.get(at..at + 8)?.try_into().ok()?))
}

fn trp_files(bytes: &[u8]) -> io::Result<HashMap<String, &[u8]>> {
    if be32(bytes, 0) != Some(TRP_MAGIC) {
        return Err(invalid("not a trophy pack"));
    }
    let count = be32(bytes, 0x10).ok_or_else(|| invalid("a broken trophy pack"))? as usize;
    let size = be32(bytes, 0x14).ok_or_else(|| invalid("a broken trophy pack"))? as usize;
    if size < 0x30 {
        return Err(invalid("a broken trophy pack"));
    }
    let mut files = HashMap::new();
    for index in 0..count {
        let at = 0x40 + index * size;
        let (Some(name), Some(offset), Some(length)) =
            (bytes.get(at..at + 32), be64(bytes, at + 0x20), be64(bytes, at + 0x28))
        else {
            return Err(invalid("a broken trophy pack"));
        };
        let end = name.iter().position(|&b| b == 0).unwrap_or(name.len());
        let name = String::from_utf8_lossy(&name[..end]).to_ascii_uppercase();
        let data = usize::try_from(offset)
            .ok()
            .zip(usize::try_from(length).ok())
            .and_then(|(offset, length)| bytes.get(offset..offset.checked_add(length)?))
            .ok_or_else(|| invalid("a broken trophy pack"))?;
        files.insert(name, data);
    }
    Ok(files)
}

fn unescape(text: &str) -> String {
    text.replace("&lt;", "<")
        .replace("&gt;", ">")
        .replace("&quot;", "\"")
        .replace("&apos;", "'")
        .replace("&amp;", "&")
        .trim()
        .to_string()
}

fn attribute(tag: &str, name: &str) -> Option<String> {
    let start = tag.find(&format!("{name}=\""))? + name.len() + 2;
    let end = tag[start..].find('"')? + start;
    Some(unescape(&tag[start..end]))
}

fn element(text: &str, name: &str) -> Option<String> {
    let open = format!("<{name}>");
    let start = text.find(&open)? + open.len();
    let end = text[start..].find(&format!("</{name}>"))? + start;
    Some(unescape(&text[start..end]))
}

fn trophy_tags(text: &str) -> Vec<(String, &str)> {
    let mut found = Vec::new();
    let mut rest = text;
    while let Some(at) = rest.find("<trophy ") {
        let Some(end) = rest[at..].find('>').map(|end| at + end) else { break };
        let tag = rest[at..=end].to_string();
        let body_end =
            if tag.ends_with("/>") { end + 1 } else { rest[end..].find("</trophy>").map_or(end + 1, |e| end + e) };
        found.push((tag, &rest[end + 1..body_end.max(end + 1)]));
        rest = &rest[end + 1..];
    }
    found
}

pub fn parse_trp(comm: &str, bytes: &[u8]) -> io::Result<Set> {
    let files = trp_files(bytes)?;
    let text = |name: &str| files.get(name).map(|data| String::from_utf8_lossy(data).into_owned());
    let (Some(conf), Some(trop)) = (text("TROPCONF.SFM"), text("TROP.SFM")) else {
        return Err(invalid("the trophy pack has no TROPCONF.SFM / TROP.SFM"));
    };
    let mut names = HashMap::new();
    for (tag, body) in trophy_tags(&trop) {
        if let Some(id) = attribute(&tag, "id").and_then(|id| id.parse::<u32>().ok()) {
            names.insert(id, (element(body, "name").unwrap_or_default(), element(body, "detail").unwrap_or_default()));
        }
    }
    let mut trophies = Vec::new();
    for (tag, _) in trophy_tags(&conf) {
        let Some(id) = attribute(&tag, "id").and_then(|id| id.parse::<u32>().ok()) else { continue };
        let (name, detail) = names.remove(&id).unwrap_or_default();
        trophies.push(Trophy {
            id,
            grade: Grade::from_ttype(&attribute(&tag, "ttype").unwrap_or_default()),
            hidden: attribute(&tag, "hidden").as_deref() == Some("yes"),
            name: if name.is_empty() { format!("Trophy {id}") } else { name },
            detail,
            icon: files.get(&format!("TROP{id:03}.PNG")).map(|data| data.to_vec()),
        });
    }
    trophies.sort_by_key(|trophy| trophy.id);
    Ok(Set {
        comm: comm.to_string(),
        title: element(&trop, "title-name").unwrap_or_else(|| comm.to_string()),
        icon: files.get("ICON0.PNG").map(|data| data.to_vec()),
        trophies,
    })
}

pub fn parse_unlocked(text: &str) -> HashMap<u32, i64> {
    let mut unlocked = HashMap::new();
    for line in text.lines() {
        let line = line.trim();
        if line.is_empty() || line.starts_with('#') {
            continue;
        }
        let mut parts = line.split_whitespace();
        if let Some(id) = parts.next().and_then(|id| id.parse::<u32>().ok()) {
            unlocked.insert(id, parts.next().and_then(|time| time.parse::<i64>().ok()).unwrap_or(0));
        }
    }
    unlocked
}

pub fn read_unlocked(userdata: &Path, comm: &str) -> HashMap<u32, i64> {
    fs::read_to_string(userdata.join("trophies").join(format!("{comm}.txt")))
        .map(|text| parse_unlocked(&text))
        .unwrap_or_default()
}

pub fn local_date(unix: i64) -> Option<String> {
    if unix <= 0 {
        return None;
    }
    let ticks = u64::try_from(unix).ok()?.checked_mul(10_000_000)?.checked_add(116_444_736_000_000_000)?;
    let file_time = FILETIME { dwLowDateTime: ticks as u32, dwHighDateTime: (ticks >> 32) as u32 };
    let mut utc =
        SYSTEMTIME { wYear: 0, wMonth: 0, wDayOfWeek: 0, wDay: 0, wHour: 0, wMinute: 0, wSecond: 0, wMilliseconds: 0 };
    let mut local = utc;
    let ok = unsafe {
        FileTimeToSystemTime(&file_time, &mut utc) != 0
            && SystemTimeToTzSpecificLocalTime(std::ptr::null(), &utc, &mut local) != 0
    };
    ok.then(|| format!("{:04}-{:02}-{:02}", local.wYear, local.wMonth, local.wDay))
}

#[cfg(test)]
mod tests {
    use super::*;

    fn trp(files: &[(&str, &[u8])]) -> Vec<u8> {
        let mut bytes = vec![0u8; 0x40 + files.len() * 0x40];
        bytes[0..4].copy_from_slice(&TRP_MAGIC.to_be_bytes());
        bytes[0x10..0x14].copy_from_slice(&(files.len() as u32).to_be_bytes());
        bytes[0x14..0x18].copy_from_slice(&0x40u32.to_be_bytes());
        for (index, (name, data)) in files.iter().enumerate() {
            let at = 0x40 + index * 0x40;
            bytes[at..at + name.len()].copy_from_slice(name.as_bytes());
            let offset = bytes.len() as u64;
            bytes[at + 0x20..at + 0x28].copy_from_slice(&offset.to_be_bytes());
            bytes[at + 0x28..at + 0x30].copy_from_slice(&(data.len() as u64).to_be_bytes());
            bytes.extend_from_slice(data);
        }
        bytes
    }

    #[test]
    fn reads_a_trophy_pack() {
        let conf = br#"<trophyconf><trophy id="000" hidden="no" ttype="P" pid="-1"></trophy>
            <trophy id="001" hidden="yes" ttype="B" pid="000"></trophy></trophyconf>"#;
        let trop = br#"<trophyconf><title-name>God of War&amp;Co</title-name>
            <trophy id="000" ttype="P"><name>All</name><detail>Every one</detail></trophy>
            <trophy id="001" ttype="B"><name>First</name><detail>A &lt;start&gt;</detail></trophy></trophyconf>"#;
        let pack = trp(&[("TROPCONF.SFM", conf), ("TROP.SFM", trop), ("TROP001.PNG", b"png"), ("ICON0.PNG", b"icon")]);
        let set = parse_trp("NPWR00001_00", &pack).unwrap();
        assert_eq!(set.title, "God of War&Co");
        assert_eq!(set.icon.as_deref(), Some(&b"icon"[..]));
        assert_eq!(set.trophies.len(), 2);
        assert_eq!(set.trophies[0].grade, Grade::Platinum);
        assert_eq!(set.trophies[0].name, "All");
        assert!(set.trophies[0].icon.is_none());
        assert_eq!(set.trophies[1].grade, Grade::Bronze);
        assert!(set.trophies[1].hidden);
        assert_eq!(set.trophies[1].detail, "A <start>");
        assert_eq!(set.trophies[1].icon.as_deref(), Some(&b"png"[..]));
    }

    #[test]
    fn refuses_what_is_no_trophy_pack() {
        assert!(parse_trp("x", b"not a pack at all, not at all").is_err());
        assert!(parse_trp("x", &trp(&[("TROP.SFM", b"")])).is_err());
    }

    #[test]
    fn reads_the_unlocked_list_the_game_writes() {
        let unlocked = parse_unlocked("# God of War: unlocked (trophy id, unix time)\n3 1700000000\n7\nbad line\n");
        assert_eq!(unlocked.len(), 2);
        assert_eq!(unlocked[&3], 1_700_000_000);
        assert_eq!(unlocked[&7], 0);
    }

    #[test]
    fn dates_are_days() {
        assert_eq!(local_date(0), None);
        let date = local_date(1_700_000_000).unwrap();
        assert!(date == "2023-11-14" || date == "2023-11-15", "{date}");
    }
}
