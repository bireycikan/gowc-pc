use std::fmt;
use std::fs;
use std::io;
use std::path::{Path, PathBuf};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Display {
    Window,
    FullScreen,
}

impl Display {
    pub const ALL: [Display; 2] = [Display::Window, Display::FullScreen];

    // the game's own Fullscreen value in settings.ini
    fn fullscreen(self) -> i32 {
        match self {
            Display::Window => 0,
            Display::FullScreen => 1,
        }
    }
}

impl fmt::Display for Display {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(match self {
            Display::Window => "Window",
            Display::FullScreen => "Full screen",
        })
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct WindowSize {
    pub width: u32,
    pub height: u32,
}

impl WindowSize {
    pub const ALL: [WindowSize; 5] = [
        WindowSize { width: 1280, height: 720 },
        WindowSize { width: 1600, height: 900 },
        WindowSize { width: 1920, height: 1080 },
        WindowSize { width: 2560, height: 1440 },
        WindowSize { width: 3840, height: 2160 },
    ];
}

impl fmt::Display for WindowSize {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{} \u{00d7} {}", self.width, self.height)
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Language {
    Japanese,
    English,
    French,
    Spanish,
    German,
    Italian,
    Dutch,
    Portuguese,
}

impl Language {
    pub const ALL: [Language; 8] = [
        Language::English,
        Language::French,
        Language::Spanish,
        Language::German,
        Language::Italian,
        Language::Dutch,
        Language::Portuguese,
        Language::Japanese,
    ];

    pub fn system_value(self) -> i32 {
        match self {
            Language::Japanese => 0,
            Language::English => 1,
            Language::French => 2,
            Language::Spanish => 3,
            Language::German => 4,
            Language::Italian => 5,
            Language::Dutch => 6,
            Language::Portuguese => 7,
        }
    }

    fn from_system_value(value: i32) -> Option<Language> {
        Language::ALL.into_iter().find(|language| language.system_value() == value)
    }
}

impl fmt::Display for Language {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(match self {
            Language::Japanese => "Japanese",
            Language::English => "English",
            Language::French => "French",
            Language::Spanish => "Spanish",
            Language::German => "German",
            Language::Italian => "Italian",
            Language::Dutch => "Dutch",
            Language::Portuguese => "Portuguese",
        })
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum EnterButton {
    Cross,
    Circle,
}

impl EnterButton {
    pub const ALL: [EnterButton; 2] = [EnterButton::Cross, EnterButton::Circle];

    pub fn system_value(self) -> i32 {
        match self {
            EnterButton::Circle => 0,
            EnterButton::Cross => 1,
        }
    }
}

impl fmt::Display for EnterButton {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(match self {
            EnterButton::Cross => "Cross",
            EnterButton::Circle => "Circle",
        })
    }
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Settings {
    pub disc: Option<PathBuf>,
    pub display: Display,
    pub size: WindowSize,
    pub language: Language,
    pub enter_button: EnterButton,
    pub userdata: Option<PathBuf>,
}

impl Default for Settings {
    fn default() -> Self {
        Settings {
            disc: None,
            display: Display::Window,
            size: WindowSize::ALL[0],
            language: Language::English,
            enter_button: EnterButton::Cross,
            userdata: None,
        }
    }
}

// What the launcher sets is kept where the port reads it: the window in the game's own settings.ini (the keys the
// game's PC Settings change too), the rest in gowc.ini. Each file keeps every other line, and only what was
// changed is written, so a size the game set that the launcher does not list stays as it is.
pub const GAME_FILE: &str = "gowc.ini";
pub const SETTINGS_FILE: &str = "settings.ini";

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum File {
    Game,
    Settings,
}

fn path_value(value: &str) -> Option<PathBuf> {
    if value.is_empty() { None } else { Some(PathBuf::from(value)) }
}

fn lines(text: &str) -> impl Iterator<Item = (String, &str)> {
    text.lines().filter_map(|line| {
        let (key, value) = line.split_once('=')?;
        Some((key.trim().to_ascii_lowercase(), value.trim().trim_matches('"')))
    })
}

// `text` with each key in `changes` set (case ignored, every line of it), the keys it lacks added at the end
pub fn merge(text: &str, changes: &[(&str, String)]) -> String {
    let newline = if text.contains("\r\n") { "\r\n" } else { "\n" };
    let mut done = vec![false; changes.len()];
    let mut out = String::new();
    for line in text.lines() {
        let key = line.split_once('=').map(|(key, _)| key.trim());
        match key.and_then(|key| changes.iter().position(|(name, _)| name.eq_ignore_ascii_case(key))) {
            Some(index) => {
                out.push_str(&format!("{}={}", changes[index].0, changes[index].1));
                done[index] = true;
            }
            None => out.push_str(line),
        }
        out.push_str(newline);
    }
    for (index, (name, value)) in changes.iter().enumerate() {
        if !done[index] {
            out.push_str(&format!("{name}={value}{newline}"));
        }
    }
    out
}

impl Settings {
    pub fn parse(game: &str, settings: &str) -> Settings {
        let mut parsed = Settings::default();
        for (key, value) in lines(game) {
            match key.as_str() {
                "disc" => parsed.disc = path_value(value),
                "userdata" => parsed.userdata = path_value(value),
                "language" => {
                    if let Some(language) = value.parse().ok().and_then(Language::from_system_value) {
                        parsed.language = language;
                    }
                }
                "enter_button" => {
                    if let Some(button) =
                        EnterButton::ALL.into_iter().find(|button| Ok(button.system_value()) == value.parse())
                    {
                        parsed.enter_button = button;
                    }
                }
                _ => {}
            }
        }
        let mut width = None;
        let mut height = None;
        for (key, value) in lines(settings) {
            match key.as_str() {
                "fullscreen" => {
                    if let Some(display) =
                        Display::ALL.into_iter().find(|display| Ok(display.fullscreen()) == value.parse())
                    {
                        parsed.display = display;
                    }
                }
                "windowwidth" => width = value.parse::<u32>().ok(),
                "windowheight" => height = value.parse::<u32>().ok(),
                _ => {}
            }
        }
        if let Some(size) =
            WindowSize::ALL.into_iter().find(|size| Some(size.width) == width && Some(size.height) == height)
        {
            parsed.size = size;
        }
        parsed
    }

    fn entries(&self) -> [(File, &'static str, String); 7] {
        let path = |path: &Option<PathBuf>| path.as_ref().map(|path| path.display().to_string()).unwrap_or_default();
        [
            (File::Game, "disc", path(&self.disc)),
            (File::Game, "userdata", path(&self.userdata)),
            (File::Game, "language", self.language.system_value().to_string()),
            (File::Game, "enter_button", self.enter_button.system_value().to_string()),
            (File::Settings, "Fullscreen", self.display.fullscreen().to_string()),
            (File::Settings, "WindowWidth", self.size.width.to_string()),
            (File::Settings, "WindowHeight", self.size.height.to_string()),
        ]
    }

    // the lines of `file` that differ from `previous`
    fn changes(&self, previous: &Settings, file: File) -> Vec<(&'static str, String)> {
        self.entries()
            .into_iter()
            .zip(previous.entries())
            .filter(|((which, _, value), (_, _, old))| *which == file && value != old)
            .map(|((_, name, value), _)| (name, value))
            .collect()
    }

    pub fn load(folder: &Path) -> Settings {
        let read = |name: &str| fs::read_to_string(folder.join(name)).unwrap_or_default();
        Settings::parse(&read(GAME_FILE), &read(SETTINGS_FILE))
    }

    // writes what differs from `previous` (the settings as they were loaded or last saved)
    pub fn save(&self, folder: &Path, previous: &Settings) -> io::Result<()> {
        for (file, name) in [(File::Game, GAME_FILE), (File::Settings, SETTINGS_FILE)] {
            let changes = self.changes(previous, file);
            if changes.is_empty() {
                continue;
            }
            let path = folder.join(name);
            let text = match fs::read_to_string(&path) {
                Ok(text) => text,
                Err(error) if error.kind() == io::ErrorKind::NotFound => String::new(),
                Err(error) => return Err(error),
            };
            fs::write(&path, merge(&text, &changes))?;
        }
        Ok(())
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn defaults_without_a_file() {
        let settings = Settings::parse("", "");
        assert_eq!(settings, Settings::default());
        assert_eq!(settings.size, WindowSize { width: 1280, height: 720 });
        assert_eq!(settings.language.system_value(), 1);
        assert_eq!(settings.enter_button.system_value(), 1);
    }

    #[test]
    fn reads_what_the_port_writes() {
        let game = "disc=\"C:\\Games\\G\u{00fc}n w\u{00e4}r.iso\"\r\nupdates=off\r\nLanguage=4\r\nenter_button=0\r\nuserdata=D:\\saves\r\n";
        let settings =
            "; God of War Collection PC settings\r\nFullscreen=1\r\nWindowWidth=2560\r\nWindowHeight=1440\r\n";
        assert_eq!(
            Settings::parse(game, settings),
            Settings {
                disc: Some(PathBuf::from("C:\\Games\\G\u{00fc}n w\u{00e4}r.iso")),
                display: Display::FullScreen,
                size: WindowSize { width: 2560, height: 1440 },
                language: Language::German,
                enter_button: EnterButton::Circle,
                userdata: Some(PathBuf::from("D:\\saves")),
            }
        );
    }

    #[test]
    fn writes_only_what_changed_and_keeps_the_rest() {
        let before = Settings::default();
        let after = Settings { language: Language::Japanese, display: Display::FullScreen, ..Settings::default() };
        assert_eq!(after.changes(&before, File::Game), [("language", "0".to_string())]);
        assert_eq!(after.changes(&before, File::Settings), [("Fullscreen", "1".to_string())]);
        assert!(before.changes(&before, File::Game).is_empty());
        let text = "; God of War Collection PC settings\r\nFULLSCREEN=0\r\nWindowWidth=1366\r\nBind.Cross=K\r\n";
        assert_eq!(
            merge(text, &after.changes(&before, File::Settings)),
            "; God of War Collection PC settings\r\nFullscreen=1\r\nWindowWidth=1366\r\nBind.Cross=K\r\n"
        );
        assert_eq!(merge("disc=D:\\gowc.iso\n", &[("language", "0".to_string())]), "disc=D:\\gowc.iso\nlanguage=0\n");
    }

    #[test]
    fn values_out_of_range_keep_the_default() {
        let settings = Settings::parse(
            "language=8\r\nenter_button=2\r\n",
            "Fullscreen=2\r\nWindowWidth=1000\r\nWindowHeight=720\r\n",
        );
        assert_eq!(settings, Settings::default());
    }

    #[test]
    fn language_values_match_the_ps3_system_language() {
        let values: Vec<i32> = Language::ALL.into_iter().map(Language::system_value).collect();
        assert_eq!(values, [1, 2, 3, 4, 5, 6, 7, 0]);
    }

    #[test]
    fn saves_and_loads_the_files() {
        let folder = std::env::temp_dir().join(format!("gowc-launcher-test-{}", std::process::id()));
        fs::create_dir_all(&folder).unwrap();
        fs::write(folder.join(SETTINGS_FILE), "VSync=0\r\n").unwrap();
        let before = Settings::load(&folder);
        let settings =
            Settings { display: Display::FullScreen, disc: Some(PathBuf::from("E:\\gowc.iso")), ..Settings::default() };
        settings.save(&folder, &before).unwrap();
        assert_eq!(Settings::load(&folder), settings);
        assert_eq!(fs::read_to_string(folder.join(SETTINGS_FILE)).unwrap(), "VSync=0\r\nFullscreen=1\r\n");
        assert_eq!(fs::read_to_string(folder.join(GAME_FILE)).unwrap(), "disc=E:\\gowc.iso\n");
        fs::remove_dir_all(&folder).unwrap();
    }
}
