#![windows_subsystem = "windows"]

mod app;
mod disc;
mod launch;
mod settings;
mod theme;
mod trophies;

use iced::{Size, window};

fn main() -> iced::Result {
    iced::application(app::Launcher::new, app::Launcher::update, app::Launcher::view)
        .title("God of War Collection")
        .theme(|_: &app::Launcher| theme::theme())
        .window(window::Settings {
            size: Size::new(1280.0, 800.0),
            min_size: Some(Size::new(960.0, 600.0)),
            position: window::Position::Centered,
            ..window::Settings::default()
        })
        .run()
}
