use std::path::PathBuf;

use iced::widget::{Space, button, column, container, image, pick_list, row, stack, text};
use iced::{Alignment, ContentFit, Element, Length, Task, window};

use crate::disc::{self, Disc, DiscError};
use crate::launch;
use crate::settings::{Display, EnterButton, Language, Settings, WindowSize};
use crate::theme;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Page {
    Home,
    Game,
    Display,
    System,
}

impl Page {
    const ALL: [Page; 4] = [Page::Home, Page::Game, Page::Display, Page::System];

    fn label(self) -> &'static str {
        match self {
            Page::Home => "Home",
            Page::Game => "Game",
            Page::Display => "Display",
            Page::System => "System",
        }
    }
}

#[derive(Debug, Clone)]
pub enum Message {
    Open(Page),
    ChooseDisc,
    DiscChosen(Option<PathBuf>),
    ChooseUserdata,
    UserdataChosen(Option<PathBuf>),
    DefaultUserdata,
    Display(Display),
    Size(WindowSize),
    Language(Language),
    EnterButton(EnterButton),
    Play,
    GameEnded(Option<String>),
}

pub struct Launcher {
    folder: PathBuf,
    settings: Settings,
    saved: Settings,
    page: Page,
    disc: Option<Result<Disc, DiscError>>,
    background: Option<image::Handle>,
    icon: Option<image::Handle>,
    running: bool,
    problem: Option<String>,
}

fn fill<'a>(style: impl Fn(&iced::Theme) -> container::Style + 'a) -> Element<'a, Message> {
    container(Space::new()).width(Length::Fill).height(Length::Fill).style(style).into()
}

fn picker<'a, T>(options: &'a [T], selected: T, on_select: fn(T) -> Message) -> Element<'a, Message>
where
    T: ToString + PartialEq + Clone + 'a,
{
    pick_list(options, Some(selected), on_select)
        .padding([8, 12])
        .width(220)
        .style(theme::picker)
        .menu_style(theme::picker_menu)
        .into()
}

impl Launcher {
    pub fn new() -> Launcher {
        let folder = launch::launcher_folder();
        let settings = Settings::load(&folder);
        let mut launcher = Launcher {
            folder,
            saved: settings.clone(),
            settings,
            page: Page::Home,
            disc: None,
            background: None,
            icon: None,
            running: false,
            problem: None,
        };
        launcher.read_disc();
        launcher
    }

    fn read_disc(&mut self) {
        self.disc = self.settings.disc.as_deref().map(disc::open_disc);
        let art = |bytes: &Option<Vec<u8>>| bytes.clone().map(image::Handle::from_bytes);
        let found = self.disc.as_ref().and_then(|disc| disc.as_ref().ok());
        self.background = found.and_then(|disc| art(&disc.background));
        self.icon = found.and_then(|disc| art(&disc.icon));
    }

    fn save(&mut self) {
        self.problem = match self.settings.save(&self.folder, &self.saved) {
            Ok(()) => {
                self.saved = self.settings.clone();
                None
            }
            Err(error) => Some(format!("The settings cannot be saved: {error}")),
        };
    }

    pub fn update(&mut self, message: Message) -> Task<Message> {
        match message {
            Message::Open(page) => self.page = page,
            Message::ChooseDisc => {
                let dialog = rfd::AsyncFileDialog::new()
                    .set_title("Choose the God of War Collection disc image")
                    .add_filter("Disc image", &["iso"]);
                return Task::perform(
                    async move { dialog.pick_file().await.map(|file| file.path().to_path_buf()) },
                    Message::DiscChosen,
                );
            }
            Message::DiscChosen(Some(path)) => {
                self.settings.disc = Some(path);
                self.read_disc();
                self.save();
            }
            Message::ChooseUserdata => {
                let dialog = rfd::AsyncFileDialog::new().set_title("Choose the folder for saved data");
                return Task::perform(
                    async move { dialog.pick_folder().await.map(|folder| folder.path().to_path_buf()) },
                    Message::UserdataChosen,
                );
            }
            Message::UserdataChosen(Some(folder)) => {
                self.settings.userdata = Some(folder);
                self.save();
            }
            Message::DiscChosen(None) | Message::UserdataChosen(None) => {}
            Message::DefaultUserdata => {
                self.settings.userdata = None;
                self.save();
            }
            Message::Display(display) => {
                self.settings.display = display;
                self.save();
            }
            Message::Size(size) => {
                self.settings.size = size;
                self.save();
            }
            Message::Language(language) => {
                self.settings.language = language;
                self.save();
            }
            Message::EnterButton(button) => {
                self.settings.enter_button = button;
                self.save();
            }
            Message::Play => return self.play(),
            Message::GameEnded(problem) => {
                self.running = false;
                self.problem = problem;
                return window::oldest().and_then(window::gain_focus);
            }
        }
        Task::none()
    }

    fn play(&mut self) -> Task<Message> {
        if self.running {
            return Task::none();
        }
        let Some(disc) = self.ready_disc() else {
            self.page = Page::Game;
            return Task::none();
        };
        self.save();
        if self.problem.is_some() {
            return Task::none();
        }
        match launch::start_game(&self.folder, &disc) {
            Ok(game) => {
                self.running = true;
                Task::perform(async move { game.wait() }, Message::GameEnded)
            }
            Err(error) => {
                self.problem = Some(format!("The game cannot be started: {error}"));
                Task::none()
            }
        }
    }

    fn ready_disc(&self) -> Option<PathBuf> {
        match &self.disc {
            Some(Ok(_)) => self.settings.disc.clone(),
            _ => None,
        }
    }

    fn disc_status(&self) -> (String, bool) {
        match &self.disc {
            None => ("Choose your God of War Collection disc image (.iso) on the Game page".to_string(), false),
            Some(Ok(disc)) => (format!("{} \u{00b7} version {}", disc.title_id, disc.version), true),
            Some(Err(error)) => (error.to_string(), false),
        }
    }

    pub fn view(&self) -> Element<'_, Message> {
        let page = match self.page {
            Page::Home => self.home(),
            Page::Game => self.game_page(),
            Page::Display => self.display_page(),
            Page::System => self.system_page(),
        };
        let mut layers = stack![fill(theme::ink)];
        if let Some(background) = &self.background {
            layers = layers.push(
                image(background.clone()).width(Length::Fill).height(Length::Fill).content_fit(ContentFit::Cover),
            );
        }
        if self.page == Page::Home {
            layers = layers.push(fill(theme::side_fade)).push(fill(theme::floor_fade));
        } else {
            layers = layers.push(fill(theme::shade(0.86)));
        }
        let content = container(layers.push(page)).width(Length::Fill).height(Length::Fill).clip(true);
        row![self.sidebar(), container(Space::new()).width(1).height(Length::Fill).style(theme::divider), content]
            .into()
    }

    fn sidebar(&self) -> Element<'_, Message> {
        let brand = column![
            text("GOD OF WAR").font(theme::HEAVY).size(18).color(theme::BRONZE),
            text("COLLECTION").font(theme::BOLD).size(11).color(theme::MUTED),
        ]
        .spacing(2);
        let mut pages = column![].spacing(4);
        for page in Page::ALL {
            let active = page == self.page;
            let marker = container(Space::new()).width(3).height(18).style(theme::nav_marker(active));
            let label = text(page.label()).font(if active { theme::BOLD } else { iced::Font::DEFAULT }).size(15);
            pages = pages.push(
                button(row![marker, label].spacing(14).align_y(Alignment::Center))
                    .width(Length::Fill)
                    .padding([11, 12])
                    .style(theme::nav(active))
                    .on_press(Message::Open(page)),
            );
        }
        let (_, ready) = self.disc_status();
        let state = if self.running {
            ("The game is running", theme::BRONZE)
        } else if ready {
            ("Disc ready", theme::MUTED)
        } else {
            ("No disc", theme::ERROR)
        };
        let footer = column![
            text(state.0).size(12).color(state.1),
            text(format!("v{}", env!("CARGO_PKG_VERSION"))).size(12).color(theme::MUTED),
        ]
        .spacing(4);
        container(column![brand, Space::new().height(36), pages, Space::new().height(Length::Fill), footer])
            .width(theme::SIDEBAR_WIDTH)
            .height(Length::Fill)
            .padding([28, 20])
            .style(theme::sidebar)
            .into()
    }

    fn chips(&self) -> Element<'_, Message> {
        let display = match self.settings.display {
            Display::Window => format!("Window {}", self.settings.size),
            Display::FullScreen => "Full screen".to_string(),
        };
        let labels = [display, self.settings.language.to_string(), format!("{} confirms", self.settings.enter_button)];
        let mut chips = row![].spacing(8);
        for label in labels {
            chips = chips.push(container(text(label).size(12)).padding([5, 12]).style(theme::chip));
        }
        chips.into()
    }

    fn home(&self) -> Element<'_, Message> {
        let (status, ready) = self.disc_status();
        let label = if self.running { "RUNNING" } else { "PLAY" };
        let mut play = button(text(label).font(theme::HEAVY).size(20)).padding([16, 64]).style(theme::play);
        if ready && !self.running {
            play = play.on_press(Message::Play);
        }
        let title: Element<'_, Message> = match &self.icon {
            Some(icon) => image(icon.clone()).height(130).into(),
            None => column![
                text("GOD OF WAR").font(theme::HEAVY).size(52),
                text("COLLECTION").font(theme::BOLD).size(18).color(theme::BRONZE),
            ]
            .spacing(2)
            .into(),
        };
        let mut block = column![
            title,
            self.chips(),
            play,
            text(status).size(12).color(if ready { theme::MUTED } else { theme::ERROR }),
        ]
        .spacing(18);
        if let Some(problem) = &self.problem {
            block = block.push(text(problem).size(12).color(theme::ERROR));
        }
        container(block).width(Length::Fill).height(Length::Fill).align_bottom(Length::Fill).padding([44, 48]).into()
    }

    fn page_frame<'a>(&self, title: &'a str, about: &'a str, rows: Vec<Element<'a, Message>>) -> Element<'a, Message> {
        let mut list = column![];
        let count = rows.len();
        for (index, setting) in rows.into_iter().enumerate() {
            list = list.push(container(setting).padding([18, 22]));
            if index + 1 < count {
                list = list.push(container(Space::new()).width(Length::Fill).height(1).style(theme::divider));
            }
        }
        let mut content = column![
            text(title).font(theme::HEAVY).size(30),
            text(about).size(13).color(theme::MUTED),
            Space::new().height(12),
            container(list).width(Length::Fill).max_width(760).style(theme::card),
        ]
        .spacing(6);
        if let Some(problem) = &self.problem {
            content = content.push(text(problem.clone()).size(12).color(theme::ERROR));
        }
        container(content).width(Length::Fill).height(Length::Fill).padding([44, 48]).into()
    }

    fn setting<'a>(
        label: &'a str,
        detail: impl Into<String>,
        detail_color: iced::Color,
        control: impl Into<Element<'a, Message>>,
    ) -> Element<'a, Message> {
        let about = column![text(label).font(theme::BOLD).size(15), text(detail.into()).size(12).color(detail_color)]
            .spacing(4)
            .width(Length::Fill);
        row![about, control.into()].spacing(24).align_y(Alignment::Center).into()
    }

    fn outline_button(label: &str, message: Message) -> Element<'_, Message> {
        button(text(label).size(14)).padding([8, 18]).style(theme::outline).on_press(message).into()
    }

    fn game_page(&self) -> Element<'_, Message> {
        let (status, ready) = self.disc_status();
        let disc = match &self.settings.disc {
            Some(path) => format!("{}\n{status}", path.display()),
            None => status,
        };
        let userdata = match &self.settings.userdata {
            Some(folder) => folder.display().to_string(),
            None => format!("{} (default)", self.folder.join("userdata").display()),
        };
        self.page_frame(
            "Game",
            "Your disc image and where the game keeps its saved data.",
            vec![
                Self::setting(
                    "Disc image",
                    disc,
                    if ready { theme::MUTED } else { theme::ERROR },
                    Self::outline_button("Browse\u{2026}", Message::ChooseDisc),
                ),
                Self::setting(
                    "Saved data",
                    userdata,
                    theme::MUTED,
                    row![
                        Self::outline_button("Browse\u{2026}", Message::ChooseUserdata),
                        Self::outline_button("Default", Message::DefaultUserdata),
                    ]
                    .spacing(8),
                ),
            ],
        )
    }

    fn display_page(&self) -> Element<'_, Message> {
        self.page_frame(
            "Display",
            "How the game's window opens. Alt+Enter switches between a window and full screen while it runs.",
            vec![
                Self::setting(
                    "Mode",
                    "A window, or a full screen without borders on the main display",
                    theme::MUTED,
                    picker(&Display::ALL, self.settings.display, Message::Display),
                ),
                Self::setting(
                    "Window size",
                    "The size of the window when the game is not full screen",
                    theme::MUTED,
                    picker(&WindowSize::ALL, self.settings.size, Message::Size),
                ),
            ],
        )
    }

    fn system_page(&self) -> Element<'_, Message> {
        self.page_frame(
            "System",
            "The PS3 system settings the game reads.",
            vec![
                Self::setting(
                    "System language",
                    "The game picks its text and voices from it",
                    theme::MUTED,
                    picker(&Language::ALL, self.settings.language, Message::Language),
                ),
                Self::setting(
                    "Enter button",
                    "The button that confirms in menus",
                    theme::MUTED,
                    picker(&EnterButton::ALL, self.settings.enter_button, Message::EnterButton),
                ),
            ],
        )
    }
}
