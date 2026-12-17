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

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Key {
    RenderHeight,
    RenderScale,
    Upscaler,
    UpscaleMode,
    Sharpness,
    AntiAliasing,
    TextureFilter,
    VSync,
    UnlockedFps,
    MaxFps,
    ShowFps,
    CameraFov,
    CameraDistance,
    Vibration,
    VibrationStrength,
    BackgroundAudio,
}

pub const UPSCALERS: [&str; 3] = ["Off", "DLSS", "FSR"];
pub const UPSCALE_MODES: [&str; 5] = ["Native", "Quality", "Balanced", "Performance", "UltraPerformance"];
pub const VIBRATION_STRENGTHS: [&str; 4] = ["Light", "Original", "Strong", "Max"];

impl Key {
    pub const ALL: [Key; 16] = [
        Key::RenderHeight,
        Key::RenderScale,
        Key::Upscaler,
        Key::UpscaleMode,
        Key::Sharpness,
        Key::AntiAliasing,
        Key::TextureFilter,
        Key::VSync,
        Key::UnlockedFps,
        Key::MaxFps,
        Key::ShowFps,
        Key::CameraFov,
        Key::CameraDistance,
        Key::Vibration,
        Key::VibrationStrength,
        Key::BackgroundAudio,
    ];

    pub fn name(self) -> &'static str {
        match self {
            Key::RenderHeight => "RenderHeight",
            Key::RenderScale => "RenderScale",
            Key::Upscaler => "Upscaler",
            Key::UpscaleMode => "UpscaleMode",
            Key::Sharpness => "Sharpness",
            Key::AntiAliasing => "AntiAliasing",
            Key::TextureFilter => "TextureFilter",
            Key::VSync => "VSync",
            Key::UnlockedFps => "UnlockedFPS",
            Key::MaxFps => "MaxFPS",
            Key::ShowFps => "ShowFPS",
            Key::CameraFov => "CameraFov",
            Key::CameraDistance => "CameraDistance",
            Key::Vibration => "Vibration",
            Key::VibrationStrength => "VibrationStrength",
            Key::BackgroundAudio => "BackgroundAudio",
        }
    }

    pub fn default_value(self) -> i32 {
        match self {
            Key::RenderHeight | Key::Upscaler | Key::AntiAliasing | Key::UnlockedFps | Key::MaxFps | Key::ShowFps => 0,
            Key::RenderScale
            | Key::UpscaleMode
            | Key::VSync
            | Key::Vibration
            | Key::VibrationStrength
            | Key::BackgroundAudio => 1,
            Key::Sharpness => 3,
            Key::TextureFilter => 2,
            Key::CameraFov | Key::CameraDistance => 100,
        }
    }

    fn range(self) -> (i32, i32) {
        match self {
            Key::RenderHeight => (0, 4320),
            Key::RenderScale => (1, 3),
            Key::Upscaler | Key::TextureFilter => (0, 2),
            Key::UpscaleMode => (0, 4),
            Key::Sharpness => (0, 10),
            Key::AntiAliasing
            | Key::VSync
            | Key::UnlockedFps
            | Key::ShowFps
            | Key::Vibration
            | Key::BackgroundAudio => (0, 1),
            Key::MaxFps => (0, 1000),
            Key::CameraFov => (75, 150),
            Key::CameraDistance => (80, 130),
            Key::VibrationStrength => (0, 3),
        }
    }

    fn names(self) -> &'static [&'static str] {
        match self {
            Key::Upscaler => &UPSCALERS,
            Key::UpscaleMode => &UPSCALE_MODES,
            Key::VibrationStrength => &VIBRATION_STRENGTHS,
            _ => &[],
        }
    }

    pub fn clamp(self, value: i32) -> i32 {
        let (low, high) = self.range();
        value.clamp(low, high)
    }

    fn parse(self, text: &str) -> Option<i32> {
        let word = text.split([' ', ';']).next().unwrap_or_default();
        if let Some(index) = self.names().iter().position(|name| name.eq_ignore_ascii_case(word)) {
            return Some(index as i32);
        }
        if self == Key::UpscaleMode && (word.eq_ignore_ascii_case("DLAA") || word.eq_ignore_ascii_case("NativeAA")) {
            return Some(0);
        }
        word.parse::<i32>().ok().map(|value| self.clamp(value))
    }

    fn format(self, value: i32) -> String {
        self.names().get(value as usize).map_or_else(|| value.to_string(), |name| name.to_string())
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
    pub updates: bool,
    pub game: [i32; Key::ALL.len()],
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
            updates: true,
            game: Key::ALL.map(Key::default_value),
        }
    }
}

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

fn on_off(value: &str) -> Option<bool> {
    match value.to_ascii_lowercase().as_str() {
        "on" | "1" | "true" => Some(true),
        "off" | "0" | "false" => Some(false),
        _ => None,
    }
}

fn lines(text: &str) -> impl Iterator<Item = (String, &str)> {
    text.lines().filter_map(|line| {
        let (key, value) = line.split_once('=')?;
        Some((key.trim().to_ascii_lowercase(), value.trim().trim_matches('"')))
    })
}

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
    pub fn get(&self, key: Key) -> i32 {
        self.game[key as usize]
    }

    pub fn set(&mut self, key: Key, value: i32) {
        self.game[key as usize] = key.clamp(value);
    }

    pub fn parse(game: &str, settings: &str) -> Settings {
        let mut parsed = Settings::default();
        for (key, value) in lines(game) {
            match key.as_str() {
                "disc" => parsed.disc = path_value(value),
                "userdata" => parsed.userdata = path_value(value),
                "updates" => {
                    if let Some(on) = on_off(value) {
                        parsed.updates = on;
                    }
                }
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
                name => {
                    if let Some(key) = Key::ALL.into_iter().find(|key| key.name().eq_ignore_ascii_case(name))
                        && let Some(value) = key.parse(value)
                    {
                        parsed.game[key as usize] = value;
                    }
                }
            }
        }
        if let Some(size) =
            WindowSize::ALL.into_iter().find(|size| Some(size.width) == width && Some(size.height) == height)
        {
            parsed.size = size;
        }
        parsed
    }

    fn entries(&self) -> Vec<(File, &'static str, String)> {
        let path = |path: &Option<PathBuf>| path.as_ref().map(|path| path.display().to_string()).unwrap_or_default();
        let mut entries = vec![
            (File::Game, "disc", path(&self.disc)),
            (File::Game, "userdata", path(&self.userdata)),
            (File::Game, "updates", (if self.updates { "on" } else { "off" }).to_string()),
            (File::Game, "language", self.language.system_value().to_string()),
            (File::Game, "enter_button", self.enter_button.system_value().to_string()),
            (File::Settings, "Fullscreen", self.display.fullscreen().to_string()),
            (File::Settings, "WindowWidth", self.size.width.to_string()),
            (File::Settings, "WindowHeight", self.size.height.to_string()),
        ];
        for key in Key::ALL {
            entries.push((File::Settings, key.name(), key.format(self.get(key))));
        }
        entries
    }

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
                updates: false,
                game: Key::ALL.map(Key::default_value),
            }
        );
    }

    #[test]
    fn reads_the_game_settings_by_name_or_number() {
        let settings = Settings::parse(
            "",
            "Upscaler=FSR\r\nUpscaleMode=DLAA\r\nVibrationStrength=Strong\r\nCameraFov=200\r\nMAXFPS=144\r\nVSync=0\r\n",
        );
        assert_eq!(settings.get(Key::Upscaler), 2);
        assert_eq!(settings.get(Key::UpscaleMode), 0);
        assert_eq!(settings.get(Key::VibrationStrength), 2);
        assert_eq!(settings.get(Key::CameraFov), 150);
        assert_eq!(settings.get(Key::MaxFps), 144);
        assert_eq!(settings.get(Key::VSync), 0);
        assert_eq!(settings.get(Key::TextureFilter), 2);
    }

    #[test]
    fn writes_the_game_settings_as_the_game_does() {
        let before = Settings::default();
        let mut after = before.clone();
        after.set(Key::Upscaler, 1);
        after.set(Key::VibrationStrength, 0);
        after.set(Key::Sharpness, 99);
        assert_eq!(
            after.changes(&before, File::Settings),
            [
                ("Upscaler", "DLSS".to_string()),
                ("Sharpness", "10".to_string()),
                ("VibrationStrength", "Light".to_string())
            ]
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
        let quiet = Settings { updates: false, ..Settings::default() };
        assert_eq!(quiet.changes(&before, File::Game), [("updates", "off".to_string())]);
        assert!(Settings::parse("updates=ON\r\n", "").updates);
        assert!(Settings::parse("updates=maybe\r\n", "").updates);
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
            Settings { display: Display::FullScreen, disc: Some(PathBuf::from("E:\\gowc.iso")), ..before.clone() };
        settings.save(&folder, &before).unwrap();
        assert_eq!(Settings::load(&folder), settings);
        assert_eq!(fs::read_to_string(folder.join(SETTINGS_FILE)).unwrap(), "VSync=0\r\nFullscreen=1\r\n");
        assert_eq!(fs::read_to_string(folder.join(GAME_FILE)).unwrap(), "disc=E:\\gowc.iso\n");
        fs::remove_dir_all(&folder).unwrap();
    }
}
