use iced::widget::{button, container, overlay::menu, pick_list};
use iced::{Background, Border, Color, Font, Shadow, Theme, color, font, gradient, theme};

pub const INK: Color = color!(0x0a0e13);
pub const SIDEBAR: Color = color!(0x0f141b);
pub const CARD: Color = color!(0x151c25);
pub const CARD_HIGH: Color = color!(0x1c2531);
pub const LINE: Color = color!(0x253040);
pub const TEXT: Color = color!(0xece6da);
pub const MUTED: Color = color!(0x8d97a5);
pub const BRONZE: Color = color!(0xc8913a);
pub const BRONZE_HIGH: Color = color!(0xe2aa52);
pub const ON_BRONZE: Color = color!(0x1a1209);
pub const ERROR: Color = color!(0xd9644a);

pub const RADIUS: f32 = 2.0;
pub const SIDEBAR_WIDTH: f32 = 232.0;

pub const BOLD: Font = Font { weight: font::Weight::Bold, ..Font::DEFAULT };
pub const HEAVY: Font = Font { weight: font::Weight::ExtraBold, ..Font::DEFAULT };

pub fn theme() -> Theme {
    Theme::custom(
        "God of War Collection",
        theme::Palette {
            background: INK,
            text: TEXT,
            primary: BRONZE,
            success: BRONZE,
            warning: BRONZE,
            danger: ERROR,
        },
    )
}

fn border(color: Color, width: f32) -> Border {
    Border { color, width, radius: RADIUS.into() }
}

fn plain(background: Option<Background>, text_color: Color, border: Border) -> button::Style {
    button::Style { background, text_color, border, shadow: Shadow::default(), snap: true }
}

pub fn play(_: &Theme, status: button::Status) -> button::Style {
    match status {
        button::Status::Active => plain(Some(BRONZE.into()), ON_BRONZE, border(BRONZE, 1.0)),
        button::Status::Hovered | button::Status::Pressed => {
            plain(Some(BRONZE_HIGH.into()), ON_BRONZE, border(BRONZE_HIGH, 1.0))
        }
        button::Status::Disabled => plain(Some(Color { a: 0.85, ..CARD }.into()), BRONZE, border(LINE, 1.0)),
    }
}

pub fn outline(_: &Theme, status: button::Status) -> button::Style {
    match status {
        button::Status::Hovered | button::Status::Pressed => {
            plain(Some(CARD_HIGH.into()), BRONZE_HIGH, border(BRONZE, 1.0))
        }
        button::Status::Active => plain(Some(CARD.into()), TEXT, border(LINE, 1.0)),
        button::Status::Disabled => plain(Some(CARD.into()), MUTED, border(LINE, 1.0)),
    }
}

pub fn nav(active: bool) -> impl Fn(&Theme, button::Status) -> button::Style {
    move |_, status| {
        let hovered = matches!(status, button::Status::Hovered | button::Status::Pressed);
        let background = if active {
            Some(CARD.into())
        } else if hovered {
            Some(Color { a: 0.5, ..CARD }.into())
        } else {
            None
        };
        let text = if active {
            TEXT
        } else if hovered {
            BRONZE_HIGH
        } else {
            MUTED
        };
        plain(background, text, Border::default())
    }
}

pub fn nav_marker(active: bool) -> impl Fn(&Theme) -> container::Style {
    move |_| container::Style { background: active.then_some(BRONZE.into()), ..container::Style::default() }
}

pub fn picker(_: &Theme, status: pick_list::Status) -> pick_list::Style {
    let edge = match status {
        pick_list::Status::Active => LINE,
        pick_list::Status::Hovered | pick_list::Status::Opened { .. } => BRONZE,
    };
    pick_list::Style {
        text_color: TEXT,
        placeholder_color: MUTED,
        handle_color: BRONZE,
        background: CARD_HIGH.into(),
        border: border(edge, 1.0),
    }
}

pub fn picker_menu(_: &Theme) -> menu::Style {
    menu::Style {
        background: CARD_HIGH.into(),
        border: border(LINE, 1.0),
        text_color: TEXT,
        selected_text_color: ON_BRONZE,
        selected_background: BRONZE.into(),
        shadow: Shadow::default(),
    }
}

pub fn sidebar(_: &Theme) -> container::Style {
    container::Style {
        background: Some(SIDEBAR.into()),
        border: Border { color: LINE, width: 0.0, radius: 0.0.into() },
        ..container::Style::default()
    }
}

pub fn divider(_: &Theme) -> container::Style {
    container::Style { background: Some(LINE.into()), ..container::Style::default() }
}

pub fn card(_: &Theme) -> container::Style {
    container::Style {
        background: Some(Color { a: 0.92, ..CARD }.into()),
        border: border(LINE, 1.0),
        ..container::Style::default()
    }
}

pub fn chip(_: &Theme) -> container::Style {
    container::Style {
        background: Some(Color { a: 0.75, ..INK }.into()),
        border: Border { color: LINE, width: 1.0, radius: 12.0.into() },
        text_color: Some(TEXT),
        ..container::Style::default()
    }
}

pub fn ink(_: &Theme) -> container::Style {
    container::Style { background: Some(INK.into()), ..container::Style::default() }
}

pub fn shade(strength: f32) -> impl Fn(&Theme) -> container::Style {
    move |_| container::Style { background: Some(Color { a: strength, ..INK }.into()), ..container::Style::default() }
}

pub fn side_fade(_: &Theme) -> container::Style {
    let fade = gradient::Linear::new(iced::Radians(std::f32::consts::FRAC_PI_2))
        .add_stop(0.0, Color { a: 0.92, ..INK })
        .add_stop(0.45, Color { a: 0.55, ..INK })
        .add_stop(1.0, Color { a: 0.0, ..INK });
    container::Style { background: Some(Background::Gradient(fade.into())), ..container::Style::default() }
}

pub fn floor_fade(_: &Theme) -> container::Style {
    let fade = gradient::Linear::new(iced::Radians(0.0))
        .add_stop(0.0, Color { a: 0.85, ..INK })
        .add_stop(0.4, Color { a: 0.0, ..INK });
    container::Style { background: Some(Background::Gradient(fade.into())), ..container::Style::default() }
}

pub const PLATINUM: Color = color!(0xc9dcff);
pub const GOLD: Color = color!(0xffcc4d);
pub const SILVER: Color = color!(0xd2d6de);
pub const BRONZE_GRADE: Color = color!(0xd18547);

pub fn bar_fill(_: &Theme) -> container::Style {
    container::Style { background: Some(BRONZE.into()), ..container::Style::default() }
}

pub fn bar_track(_: &Theme) -> container::Style {
    container::Style { background: Some(LINE.into()), ..container::Style::default() }
}

pub fn tile(_: &Theme) -> container::Style {
    container::Style {
        background: Some(INK.into()),
        border: border(LINE, 1.0),
        text_color: Some(MUTED),
        ..container::Style::default()
    }
}
