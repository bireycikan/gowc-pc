#![windows_subsystem = "windows"]

mod app;
mod disc;
mod launch;
mod net;
mod settings;
mod theme;
mod trophies;
mod update;
mod wheel;

use std::io::Write;
use std::process::ExitCode;

use iced::{Size, window};

const ICON: &[u8] = include_bytes!("../../res/gowc-launcher_256.png");

fn say(line: &str) {
    let mut out = std::io::stdout();
    let _ = writeln!(out, "{line}");
    let _ = out.flush();
}

fn update_from_command_line() -> ExitCode {
    let folder = launch::launcher_folder();
    update::clean(&folder);
    let release = match update::latest() {
        Ok(release) => release,
        Err(error) => {
            say(&error);
            return ExitCode::FAILURE;
        }
    };
    if !release.is_newer() {
        say(&format!("up to date: v{} (latest v{})", update::Version::current(), release.version));
        return ExitCode::SUCCESS;
    }
    say(&format!("updating v{} -> v{}", update::Version::current(), release.version));
    match update::download_and_install(&folder, &release, |_| {}) {
        Ok(()) => {
            say(&format!("installed v{}", release.version));
            ExitCode::SUCCESS
        }
        Err(error) => {
            say(&error);
            ExitCode::FAILURE
        }
    }
}

fn main() -> ExitCode {
    if std::env::args().nth(1).as_deref() == Some("--update") {
        return update_from_command_line();
    }
    let result = iced::application(app::Launcher::new, app::Launcher::update, app::Launcher::view)
        .title("God of War Collection")
        .theme(|_: &app::Launcher| theme::theme())
        .subscription(app::Launcher::subscription)
        .window(window::Settings {
            size: Size::new(1280.0, 800.0),
            min_size: Some(Size::new(960.0, 600.0)),
            position: window::Position::Centered,
            icon: window::icon::from_file_data(ICON, None).ok(),
            ..window::Settings::default()
        })
        .run();
    if result.is_ok() { ExitCode::SUCCESS } else { ExitCode::FAILURE }
}
