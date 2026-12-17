use std::collections::HashMap;
use std::fmt;
use std::path::{Path, PathBuf};
use std::time::{Duration, Instant};

use iced::widget::operation;
use iced::widget::{Space, button, column, container, image, pick_list, row, scrollable, stack, text};
use iced::{Alignment, ContentFit, Element, Length, Subscription, Task, window};

use crate::disc::{self, Disc, DiscError};
use crate::launch;
use crate::settings::{Display, EnterButton, Key, Settings, WindowSize};
use crate::theme;
use crate::trophies::{self, Grade};
use crate::update::{self, Progress, Release};
use crate::wheel::{Glide, wheel};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Page {
    Home,
    Game,
    Display,
    Graphics,
    Gameplay,
    Trophies,
    System,
    Updates,
}

impl Page {
    const ALL: [Page; 8] = [
        Page::Home,
        Page::Game,
        Page::Display,
        Page::Graphics,
        Page::Gameplay,
        Page::Trophies,
        Page::System,
        Page::Updates,
    ];

    fn label(self) -> &'static str {
        match self {
            Page::Home => "Home",
            Page::Game => "Game",
            Page::Display => "Display",
            Page::Graphics => "Graphics",
            Page::Gameplay => "Gameplay",
            Page::Trophies => "Trophies",
            Page::System => "System",
            Page::Updates => "Updates",
        }
    }

    fn keys(self) -> &'static [Key] {
        match self {
            Page::Graphics => &[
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
            ],
            Page::Gameplay => {
                &[Key::CameraFov, Key::CameraDistance, Key::Vibration, Key::VibrationStrength, Key::BackgroundAudio]
            }
            _ => &[],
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
    EnterButton(EnterButton),
    Set(Key, i32),
    Resolution(i32),
    Vibration(i32),
    Reset(Page),
    Play,
    GameEnded(Option<String>),
    CheckForUpdates,
    Checked(Result<Release, String>),
    InstallUpdate,
    UpdateProgress(Progress),
    CheckAtStartup(i32),
    ReleaseNotes,
    Opened(window::Id),
    Wheel(f32),
    Scrolled(scrollable::Viewport),
    Frame(Instant),
}

#[derive(Debug, Clone, PartialEq)]
enum UpdateState {
    Idle,
    Checking,
    UpToDate,
    Updated,
    Available(Release),
    Downloading { release: Release, done: u64, total: Option<u64> },
    Installing(Release),
    Failed(String),
}

#[derive(Debug, Clone, PartialEq)]
struct Choice {
    value: i32,
    label: String,
}

impl fmt::Display for Choice {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(&self.label)
    }
}

fn choice(value: i32, label: impl Into<String>) -> Choice {
    Choice { value, label: label.into() }
}

const RESOLUTIONS: [(i32, &str); 4] = [(720, "720p"), (1080, "1080p"), (1440, "1440p"), (2160, "4K")];
const MAX_FPS: [i32; 6] = [60, 90, 120, 144, 165, 240];
const PAGE_SCROLL: &str = "page";
const COVER: &[u8] = include_bytes!("../../res/gowc-launcher_background.jpg");
const VIBRATION: [&str; 5] = ["Off", "Light", "Original", "Strong", "Max"];

struct TrophySet {
    set: trophies::Set,
    icon: Option<image::Handle>,
    icons: Vec<Option<image::Handle>>,
    unlocked: HashMap<u32, i64>,
}

pub struct Launcher {
    folder: PathBuf,
    settings: Settings,
    saved: Settings,
    page: Page,
    disc: Option<Result<Disc, DiscError>>,
    cover: image::Handle,
    trophies: Vec<TrophySet>,
    upscalers: [bool; 3],
    running: bool,
    problem: Option<String>,
    update: UpdateState,
    glide: Glide,
    last_frame: Option<Instant>,
    come_forward: bool,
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

fn choices<'a>(
    mut options: Vec<Choice>,
    current: i32,
    custom: impl Into<String>,
    on_select: impl Fn(i32) -> Message + 'a,
) -> Element<'a, Message> {
    if !options.iter().any(|option| option.value == current) {
        options.push(choice(current, custom));
    }
    let selected = options.iter().find(|option| option.value == current).cloned();
    pick_list(options, selected, move |picked: Choice| on_select(picked.value))
        .padding([8, 12])
        .width(220)
        .style(theme::picker)
        .menu_style(theme::picker_menu)
        .into()
}

fn on_off(on: &str, off: &str) -> Vec<Choice> {
    vec![choice(1, on), choice(0, off)]
}

fn percent_steps(low: i32, high: i32) -> Vec<Choice> {
    (low..=high)
        .step_by(5)
        .map(|value| choice(value, if value == 100 { "100% (game)".to_string() } else { format!("{value}%") }))
        .collect()
}

fn upscalers_in(folder: &Path) -> [bool; 3] {
    let all = |names: &[&str]| names.iter().all(|name| folder.join(name).is_file());
    [
        true,
        all(&["gowc_ngx.dll", "nvngx_dlss.dll"]),
        all(&["amd_fidelityfx_loader_dx12.dll", "amd_fidelityfx_upscaler_dx12.dll"]),
    ]
}

fn grade_color(grade: Grade) -> iced::Color {
    match grade {
        Grade::Platinum => theme::PLATINUM,
        Grade::Gold => theme::GOLD,
        Grade::Silver => theme::SILVER,
        Grade::Bronze => theme::BRONZE_GRADE,
    }
}

impl Launcher {
    pub fn new() -> (Launcher, Task<Message>) {
        let folder = launch::launcher_folder();
        update::clean(&folder);
        let settings = Settings::load(&folder);
        let mut launcher = Launcher {
            upscalers: upscalers_in(&folder),
            folder,
            saved: settings.clone(),
            settings,
            page: Page::Home,
            disc: None,
            cover: image::Handle::from_bytes(COVER),
            trophies: Vec::new(),
            running: false,
            problem: None,
            update: UpdateState::Idle,
            glide: Glide::default(),
            last_frame: None,
            come_forward: false,
        };
        launcher.read_disc();
        let check = if std::env::args().any(|arg| arg == update::UPDATED) {
            launcher.update = UpdateState::Updated;
            launcher.come_forward = true;
            Task::none()
        } else if launcher.settings.updates {
            launcher.check_for_updates()
        } else {
            Task::none()
        };
        (launcher, check)
    }

    fn check_for_updates(&mut self) -> Task<Message> {
        if self.updating() || self.update == UpdateState::Checking {
            return Task::none();
        }
        self.update = UpdateState::Checking;
        Task::perform(async { update::latest() }, Message::Checked)
    }

    fn updating(&self) -> bool {
        matches!(self.update, UpdateState::Downloading { .. } | UpdateState::Installing(_))
    }

    fn available(&self) -> Option<&Release> {
        match &self.update {
            UpdateState::Available(release) => Some(release),
            _ => None,
        }
    }

    fn install_update(&mut self) -> Task<Message> {
        let Some(release) = self.available().cloned() else { return Task::none() };
        if self.running {
            self.update = UpdateState::Failed("Close the game before updating".to_string());
            return Task::none();
        }
        let folder = self.folder.clone();
        let (sender, receiver) = iced::futures::channel::mpsc::unbounded();
        let job = release.clone();
        std::thread::spawn(move || {
            let report = |progress| {
                let _ = sender.unbounded_send(progress);
            };
            let ending = match update::download_and_install(&folder, &job, report) {
                Ok(()) => Progress::Installed(job.version),
                Err(error) => Progress::Failed(error),
            };
            report(ending);
        });
        self.update = UpdateState::Downloading { release, done: 0, total: None };
        Task::run(receiver, Message::UpdateProgress)
    }

    fn update_progress(&mut self, progress: Progress) -> Task<Message> {
        match progress {
            Progress::Downloading { done, total } => {
                if let UpdateState::Downloading { release, .. } = &self.update {
                    self.update = UpdateState::Downloading { release: release.clone(), done, total };
                }
            }
            Progress::Installing => {
                if let UpdateState::Downloading { release, .. } = &self.update {
                    self.update = UpdateState::Installing(release.clone());
                }
            }
            Progress::Installed(version) => match update::restart(&self.folder) {
                Ok(()) => return iced::exit(),
                Err(error) => {
                    self.update = UpdateState::Failed(format!(
                        "Version {version} is installed, but the launcher cannot start again ({error}); start it yourself"
                    ));
                }
            },
            Progress::Failed(error) => self.update = UpdateState::Failed(error),
        }
        Task::none()
    }

    fn userdata_folder(&self) -> PathBuf {
        match &self.settings.userdata {
            Some(folder) if folder.is_relative() => self.folder.join(folder),
            Some(folder) => folder.clone(),
            None => self.folder.join("userdata"),
        }
    }

    fn read_disc(&mut self) {
        self.disc = self.settings.disc.as_deref().map(disc::open_disc);
        let art = |bytes: &Option<Vec<u8>>| bytes.clone().map(image::Handle::from_bytes);
        let found = self.disc.as_ref().and_then(|disc| disc.as_ref().ok());
        self.trophies = found
            .map(|disc| {
                disc.trophies
                    .iter()
                    .map(|set| TrophySet {
                        icon: art(&set.icon),
                        icons: set.trophies.iter().map(|trophy| art(&trophy.icon)).collect(),
                        unlocked: HashMap::new(),
                        set: set.clone(),
                    })
                    .collect()
            })
            .unwrap_or_default();
        self.read_unlocked();
    }

    fn read_unlocked(&mut self) {
        let userdata = self.userdata_folder();
        for set in &mut self.trophies {
            set.unlocked = trophies::read_unlocked(&userdata, &set.set.comm);
        }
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
            Message::Open(page) => {
                if page == Page::Trophies {
                    self.read_unlocked();
                }
                self.page = page;
                self.glide = Glide::default();
                self.last_frame = None;
                return operation::scroll_to(PAGE_SCROLL, operation::AbsoluteOffset { x: 0.0, y: 0.0 });
            }
            Message::Opened(id) => {
                self.come_forward = false;
                return Task::batch([
                    window::gain_focus(id),
                    window::request_user_attention(id, Some(window::UserAttention::Informational)),
                ]);
            }
            Message::Wheel(distance) => self.glide.push(distance),
            Message::Scrolled(viewport) => {
                let limit = viewport.content_bounds().height - viewport.bounds().height;
                self.glide.seen(viewport.absolute_offset().y, limit);
            }
            Message::Frame(now) => {
                let elapsed = self.last_frame.map_or(Duration::from_millis(16), |last| now - last);
                let offset = self.glide.step(elapsed);
                self.last_frame = self.glide.moving.then_some(now);
                return operation::scroll_to(PAGE_SCROLL, offset);
            }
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
                self.read_unlocked();
                self.save();
            }
            Message::DiscChosen(None) | Message::UserdataChosen(None) => {}
            Message::DefaultUserdata => {
                self.settings.userdata = None;
                self.read_unlocked();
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
            Message::EnterButton(button) => {
                self.settings.enter_button = button;
                self.save();
            }
            Message::Set(key, value) => {
                self.settings.set(key, value);
                self.save();
            }
            Message::Resolution(lines) => {
                if lines == 1080 {
                    self.settings.set(Key::RenderHeight, 1080);
                } else if RESOLUTIONS.iter().any(|(known, _)| *known == lines) {
                    self.settings.set(Key::RenderHeight, 0);
                    self.settings.set(Key::RenderScale, lines / 720);
                }
                self.save();
            }
            Message::Vibration(level) => {
                self.settings.set(Key::Vibration, i32::from(level > 0));
                if level > 0 {
                    self.settings.set(Key::VibrationStrength, level - 1);
                }
                self.save();
            }
            Message::Reset(page) => {
                for key in page.keys() {
                    self.settings.set(*key, key.default_value());
                }
                self.save();
            }
            Message::Play => return self.play(),
            Message::CheckForUpdates => return self.check_for_updates(),
            Message::Checked(result) => {
                self.update = match result {
                    Ok(release) if release.is_newer() => UpdateState::Available(release),
                    Ok(_) => UpdateState::UpToDate,
                    Err(error) => UpdateState::Failed(error),
                };
            }
            Message::InstallUpdate => return self.install_update(),
            Message::UpdateProgress(progress) => return self.update_progress(progress),
            Message::CheckAtStartup(on) => {
                self.settings.updates = on != 0;
                self.save();
            }
            Message::ReleaseNotes => {
                if let Some(release) = self.available()
                    && release.page.starts_with("https://")
                {
                    let _ = std::process::Command::new("explorer.exe").arg(&release.page).spawn();
                }
            }
            Message::GameEnded(problem) => {
                self.running = false;
                self.problem = problem;
                self.settings = Settings::load(&self.folder);
                self.saved = self.settings.clone();
                self.read_unlocked();
                return window::oldest().and_then(window::gain_focus);
            }
        }
        Task::none()
    }

    fn play(&mut self) -> Task<Message> {
        if self.running || self.updating() {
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

    pub fn subscription(&self) -> Subscription<Message> {
        let frames = if self.glide.moving { window::frames().map(Message::Frame) } else { Subscription::none() };
        let opened = if self.come_forward { window::open_events().map(Message::Opened) } else { Subscription::none() };
        Subscription::batch([frames, opened])
    }

    fn page_scroll<'a>(content: impl Into<Element<'a, Message>>) -> Element<'a, Message> {
        wheel(scrollable(content).id(PAGE_SCROLL).on_scroll(Message::Scrolled).height(Length::Fill), Message::Wheel)
            .into()
    }

    pub fn view(&self) -> Element<'_, Message> {
        let page = match self.page {
            Page::Home => self.home(),
            Page::Game => self.game_page(),
            Page::Display => self.display_page(),
            Page::Graphics => self.graphics_page(),
            Page::Gameplay => self.gameplay_page(),
            Page::Trophies => self.trophies_page(),
            Page::System => self.system_page(),
            Page::Updates => self.updates_page(),
        };
        let mut layers = stack![fill(theme::ink)];
        layers = layers
            .push(image(self.cover.clone()).width(Length::Fill).height(Length::Fill).content_fit(ContentFit::Cover));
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
        let mut footer = column![
            text(state.0).size(12).color(state.1),
            text(format!("v{}", env!("CARGO_PKG_VERSION"))).size(12).color(theme::MUTED),
        ]
        .spacing(4);
        if let Some(release) = self.available() {
            footer = footer.push(
                button(text(format!("v{} is available", release.version)).size(12).color(theme::BRONZE_HIGH))
                    .padding(0)
                    .style(theme::nav(false))
                    .on_press(Message::Open(Page::Updates)),
            );
        }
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
        let labels = [display, format!("{} confirms", self.settings.enter_button)];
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
        if ready && !self.running && !self.updating() {
            play = play.on_press(Message::Play);
        }
        let mut block =
            column![self.chips(), play, text(status).size(12).color(if ready { theme::MUTED } else { theme::ERROR }),]
                .spacing(18);
        if let Some(problem) = &self.problem {
            block = block.push(text(problem).size(12).color(theme::ERROR));
        }
        if let Some(release) = self.available() {
            block = block.push(
                row![
                    text(format!("Version {} is available", release.version)).size(13).color(theme::BRONZE_HIGH),
                    Self::outline_button("Update\u{2026}", Message::Open(Page::Updates)),
                ]
                .spacing(14)
                .align_y(Alignment::Center),
            );
        }
        container(block).width(Length::Fill).height(Length::Fill).align_bottom(Length::Fill).padding([44, 48]).into()
    }

    fn page_frame<'a>(
        &self,
        title: &'a str,
        about: &'a str,
        rows: Vec<Element<'a, Message>>,
        reset: Option<Page>,
    ) -> Element<'a, Message> {
        let mut list = column![];
        let count = rows.len();
        for (index, setting) in rows.into_iter().enumerate() {
            list = list.push(container(setting).padding([18, 22]));
            if index + 1 < count {
                list = list.push(container(Space::new()).width(Length::Fill).height(1).style(theme::divider));
            }
        }
        let mut heading = row![
            column![text(title).font(theme::HEAVY).size(30), text(about).size(13).color(theme::MUTED)]
                .spacing(6)
                .width(Length::Fill)
        ]
        .align_y(Alignment::End);
        if let Some(page) = reset {
            heading = heading.push(Self::outline_button("Reset to defaults", Message::Reset(page)));
        }
        let mut content = column![
            container(heading).max_width(760),
            Space::new().height(12),
            container(list).width(Length::Fill).max_width(760).style(theme::card),
        ]
        .spacing(6);
        if let Some(problem) = &self.problem {
            content = content.push(text(problem.clone()).size(12).color(theme::ERROR));
        }
        Self::page_scroll(container(content).width(Length::Fill).padding([44, 48]))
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
            None,
        )
    }

    fn display_page(&self) -> Element<'_, Message> {
        self.page_frame(
            "Display",
            "How the game's window opens. While the game runs, Alt+Enter or F11 switches between a window and full \
             screen, and F3 shows or hides the frame rate counter.",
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
                Self::setting(
                    "Frame rate counter",
                    "A small counter in the top-left corner (F3 in the game)",
                    theme::MUTED,
                    choices(on_off("Shown", "Hidden"), self.settings.get(Key::ShowFps), "", |v| {
                        Message::Set(Key::ShowFps, v)
                    }),
                ),
            ],
            None,
        )
    }

    fn graphics_page(&self) -> Element<'_, Message> {
        let s = &self.settings;
        let upscaler = s.get(Key::Upscaler);
        let height = s.get(Key::RenderHeight);
        let lines = if height > 0 { height } else { 720 * s.get(Key::RenderScale) };
        let resolutions = RESOLUTIONS.iter().map(|(value, label)| choice(*value, *label)).collect();
        let names = ["Off", "NVIDIA DLSS", "AMD FSR"];
        let upscalers = (0..3)
            .filter(|&which| self.upscalers[which as usize] || which == upscaler)
            .map(|which| {
                let label = if self.upscalers[which as usize] {
                    names[which as usize].to_string()
                } else {
                    format!("{} (not installed)", names[which as usize])
                };
                choice(which, label)
            })
            .collect();
        let native = if upscaler == 1 { "DLAA" } else { "Native AA" };
        let modes = vec![
            choice(0, native),
            choice(1, "Quality"),
            choice(2, "Balanced"),
            choice(3, "Performance"),
            choice(4, "Ultra Performance"),
        ];
        let sharpness = (0..=10).map(|value| choice(value, value.to_string())).collect();
        let mut max_fps = vec![choice(0, "Refresh rate")];
        max_fps.extend(MAX_FPS.iter().map(|&value| choice(value, format!("{value} FPS"))));
        let installed = if self.upscalers[1] || self.upscalers[2] {
            "Renders below the window size and upscales to it"
        } else {
            "Needs the DLSS or FSR files next to the launcher (third_party/README.md)"
        };
        let upscaler_on = if upscaler > 0 { "" } else { "; used when an upscaler is on" };
        self.page_frame(
            "Graphics",
            "How the game draws. Changes apply the next time the game starts.",
            vec![
                Self::setting(
                    "Resolution",
                    if upscaler > 0 { "The upscaler sets it while it is on" } else { "The size the game draws at" },
                    theme::MUTED,
                    choices(resolutions, lines, format!("{lines}p"), Message::Resolution),
                ),
                Self::setting(
                    "Upscaler",
                    installed,
                    theme::MUTED,
                    choices(upscalers, upscaler, "", |v| Message::Set(Key::Upscaler, v)),
                ),
                Self::setting(
                    "Upscaler mode",
                    format!("Quality against speed{upscaler_on}"),
                    theme::MUTED,
                    choices(modes, s.get(Key::UpscaleMode), "", |v| Message::Set(Key::UpscaleMode, v)),
                ),
                Self::setting(
                    "Sharpness",
                    format!("Sharpening after the upscaler{upscaler_on}"),
                    theme::MUTED,
                    choices(sharpness, s.get(Key::Sharpness), "", |v| Message::Set(Key::Sharpness, v)),
                ),
                Self::setting(
                    "Anti-aliasing",
                    "Smooths jagged edges; the upscaler does its own while it is on",
                    theme::MUTED,
                    choices(vec![choice(0, "Game's own"), choice(1, "FXAA")], s.get(Key::AntiAliasing), "", |v| {
                        Message::Set(Key::AntiAliasing, v)
                    }),
                ),
                Self::setting(
                    "Texture filtering",
                    "Anisotropic filtering of surfaces seen at an angle",
                    theme::MUTED,
                    choices(
                        vec![choice(0, "Game's own"), choice(1, "8x"), choice(2, "16x")],
                        s.get(Key::TextureFilter),
                        "",
                        |v| Message::Set(Key::TextureFilter, v),
                    ),
                ),
                Self::setting(
                    "VSync",
                    "Waits for the display, so the picture never tears",
                    theme::MUTED,
                    choices(on_off("On", "Off"), s.get(Key::VSync), "", |v| Message::Set(Key::VSync, v)),
                ),
                Self::setting(
                    "Frame rate",
                    "The PS3's 60 frames a second, or as many as the PC can show",
                    theme::MUTED,
                    choices(vec![choice(0, "60 FPS"), choice(1, "Unlocked")], s.get(Key::UnlockedFps), "", |v| {
                        Message::Set(Key::UnlockedFps, v)
                    }),
                ),
                Self::setting(
                    "Max FPS",
                    "The limit of an unlocked frame rate",
                    theme::MUTED,
                    choices(max_fps, s.get(Key::MaxFps), format!("{} FPS", s.get(Key::MaxFps)), |v| {
                        Message::Set(Key::MaxFps, v)
                    }),
                ),
            ],
            Some(Page::Graphics),
        )
    }

    fn gameplay_page(&self) -> Element<'_, Message> {
        let s = &self.settings;
        let vibration = if s.get(Key::Vibration) == 0 { 0 } else { s.get(Key::VibrationStrength) + 1 };
        let levels = VIBRATION.iter().enumerate().map(|(level, label)| choice(level as i32, *label)).collect();
        self.page_frame(
            "Gameplay",
            "The camera, the controller's vibration and the sound.",
            vec![
                Self::setting(
                    "Field of view",
                    "How wide the gameplay camera sees",
                    theme::MUTED,
                    choices(
                        percent_steps(75, 150),
                        s.get(Key::CameraFov),
                        format!("{}%", s.get(Key::CameraFov)),
                        |v| Message::Set(Key::CameraFov, v),
                    ),
                ),
                Self::setting(
                    "Camera distance",
                    "How far the gameplay camera stays from Kratos",
                    theme::MUTED,
                    choices(
                        percent_steps(80, 130),
                        s.get(Key::CameraDistance),
                        format!("{}%", s.get(Key::CameraDistance)),
                        |v| Message::Set(Key::CameraDistance, v),
                    ),
                ),
                Self::setting(
                    "Vibration",
                    "The controller's rumble; Original is the PS3's",
                    theme::MUTED,
                    choices(levels, vibration, "", Message::Vibration),
                ),
                Self::setting(
                    "Background audio",
                    "Whether the game keeps playing sound while its window is not in front",
                    theme::MUTED,
                    choices(on_off("On", "Muted"), s.get(Key::BackgroundAudio), "", |v| {
                        Message::Set(Key::BackgroundAudio, v)
                    }),
                ),
            ],
            Some(Page::Gameplay),
        )
    }

    fn trophy_set(set: &TrophySet) -> Element<'_, Message> {
        let total = set.set.trophies.len();
        let got = set.set.trophies.iter().filter(|trophy| set.unlocked.contains_key(&trophy.id)).count();
        let percent = (got * 100).checked_div(total).unwrap_or(0);
        let bar: Element<'_, Message> = if got == 0 || got == total {
            container(Space::new())
                .width(Length::Fill)
                .height(4)
                .style(if got == 0 { theme::bar_track } else { theme::bar_fill })
                .into()
        } else {
            row![
                container(Space::new()).width(Length::FillPortion(got as u16)).height(4).style(theme::bar_fill),
                container(Space::new())
                    .width(Length::FillPortion((total - got) as u16))
                    .height(4)
                    .style(theme::bar_track),
            ]
            .into()
        };
        let mut heading = row![].spacing(16).align_y(Alignment::Center);
        if let Some(icon) = &set.icon {
            heading = heading.push(image(icon.clone()).height(56));
        }
        heading = heading.push(
            column![
                text(set.set.title.clone()).font(theme::HEAVY).size(20),
                text(format!("{got} of {total} unlocked \u{00b7} {percent}%")).size(12).color(theme::MUTED),
            ]
            .spacing(4),
        );
        let mut list = column![];
        for (index, trophy) in set.set.trophies.iter().enumerate() {
            let unlocked = set.unlocked.get(&trophy.id);
            let secret = trophy.hidden && unlocked.is_none();
            let tile: Element<'_, Message> = match (&set.icons[index], secret) {
                (Some(icon), false) => image(icon.clone())
                    .width(48)
                    .height(48)
                    .opacity(if unlocked.is_some() { 1.0_f32 } else { 0.35_f32 })
                    .into(),
                _ => container(text(if secret { "?" } else { "" }).size(20))
                    .width(48)
                    .height(48)
                    .center_x(48)
                    .center_y(48)
                    .style(theme::tile)
                    .into(),
            };
            let (name, detail) = if secret {
                ("Hidden trophy".to_string(), "Unlock it to see what it is".to_string())
            } else {
                (trophy.name.clone(), trophy.detail.clone())
            };
            let when = match unlocked {
                Some(&time) => trophies::local_date(time).unwrap_or_else(|| "Unlocked".to_string()),
                None => "Locked".to_string(),
            };
            let about = column![
                text(name).font(theme::BOLD).size(15).color(if unlocked.is_some() {
                    theme::TEXT
                } else {
                    theme::MUTED
                }),
                text(detail).size(12).color(theme::MUTED),
            ]
            .spacing(4)
            .width(Length::Fill);
            let grade = column![
                text(trophy.grade.to_string()).font(theme::BOLD).size(13).color(grade_color(trophy.grade)),
                text(when).size(12).color(theme::MUTED),
            ]
            .spacing(4)
            .align_x(Alignment::End)
            .width(110);
            if index > 0 {
                list = list.push(container(Space::new()).width(Length::Fill).height(1).style(theme::divider));
            }
            list =
                list.push(container(row![tile, about, grade].spacing(16).align_y(Alignment::Center)).padding([12, 22]));
        }
        column![heading, bar, container(list).width(Length::Fill).style(theme::card)].spacing(12).max_width(760).into()
    }

    fn trophies_page(&self) -> Element<'_, Message> {
        let mut content = column![
            text("Trophies").font(theme::HEAVY).size(30),
            text("The games' own PS3 trophies, kept in the trophies folder of your saved data.")
                .size(13)
                .color(theme::MUTED),
            Space::new().height(12),
        ]
        .spacing(6);
        if self.trophies.is_empty() {
            let note = match &self.disc {
                Some(Ok(_)) => "The disc image has no trophy packs",
                _ => "Choose your disc image on the Game page to see the trophies",
            };
            content = content.push(text(note).size(13).color(theme::MUTED));
        }
        for set in &self.trophies {
            content = content.push(Self::trophy_set(set)).push(Space::new().height(24));
        }
        Self::page_scroll(container(content).width(Length::Fill).padding([44, 48]))
    }

    fn update_status(&self) -> (String, iced::Color) {
        match &self.update {
            UpdateState::Idle => ("Not checked yet".to_string(), theme::MUTED),
            UpdateState::Checking => ("Checking GitHub for a new version\u{2026}".to_string(), theme::MUTED),
            UpdateState::UpToDate => ("This is the latest version".to_string(), theme::MUTED),
            UpdateState::Updated => ("Updated to this version".to_string(), theme::BRONZE_HIGH),
            UpdateState::Available(release) => {
                (format!("Version {} is available", release.version), theme::BRONZE_HIGH)
            }
            UpdateState::Downloading { release, done, total } => {
                let amount = match total {
                    Some(total) if *total > 0 => format!("{}%", done * 100 / total),
                    _ => format!("{:.1} MB", *done as f64 / 1_048_576.0),
                };
                (format!("Downloading version {} \u{00b7} {amount}", release.version), theme::BRONZE_HIGH)
            }
            UpdateState::Installing(release) => {
                (format!("Installing version {}\u{2026}", release.version), theme::BRONZE_HIGH)
            }
            UpdateState::Failed(error) => (error.clone(), theme::ERROR),
        }
    }

    fn updates_page(&self) -> Element<'_, Message> {
        let (status, color) = self.update_status();
        let control: Element<'_, Message> = match &self.update {
            UpdateState::Available(release) => row![
                Self::outline_button("Release notes", Message::ReleaseNotes),
                button(text(format!("Update to {}", release.version)).font(theme::BOLD).size(14))
                    .padding([8, 18])
                    .style(theme::play)
                    .on_press_maybe((!self.running).then_some(Message::InstallUpdate)),
            ]
            .spacing(8)
            .into(),
            UpdateState::Checking | UpdateState::Downloading { .. } | UpdateState::Installing(_) => {
                button(text("Check for updates").size(14)).padding([8, 18]).style(theme::outline).into()
            }
            _ => Self::outline_button("Check for updates", Message::CheckForUpdates),
        };
        let mut rows = vec![
            Self::setting("Version", format!("v{} \u{00b7} {status}", env!("CARGO_PKG_VERSION")), color, control),
            Self::setting(
                "Check at startup",
                "Looks for a new version each time the launcher opens",
                theme::MUTED,
                choices(on_off("On", "Off"), i32::from(self.settings.updates), "", Message::CheckAtStartup),
            ),
        ];
        if let Some(release) = self.available() {
            let notes = release.notes.trim();
            let notes = if notes.is_empty() { "No notes for this version." } else { notes };
            rows.push(
                column![
                    text(format!("What's new in {}", release.version)).font(theme::BOLD).size(15),
                    text(notes.to_string()).size(12).color(theme::MUTED),
                ]
                .spacing(8)
                .into(),
            );
        }
        self.page_frame(
            "Updates",
            "New versions come from the port's GitHub releases. Updating replaces the port's programs and keeps \
             your disc image, saved data and settings; the launcher starts again when it is done.",
            rows,
            None,
        )
    }

    fn system_page(&self) -> Element<'_, Message> {
        self.page_frame(
            "System",
            "The PS3 system settings the game reads.",
            vec![Self::setting(
                "Enter button",
                "The button that confirms in menus",
                theme::MUTED,
                picker(&EnterButton::ALL, self.settings.enter_button, Message::EnterButton),
            )],
            None,
        )
    }
}
