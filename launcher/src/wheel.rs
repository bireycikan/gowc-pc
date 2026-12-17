use std::time::Duration;

use iced::advanced::widget::{Operation, Tree};
use iced::advanced::{Clipboard, Layout, Shell, layout, mouse, overlay, renderer};
use iced::widget::operation::AbsoluteOffset;
use iced::{Element, Event, Length, Rectangle, Size, Vector};

pub const NOTCH: f32 = 90.0;
const HALF_LIFE: Duration = Duration::from_millis(45);

pub struct Wheel<'a, Message, Theme, Renderer> {
    content: Element<'a, Message, Theme, Renderer>,
    on_wheel: Box<dyn Fn(f32) -> Message + 'a>,
}

pub fn wheel<'a, Message, Theme, Renderer>(
    content: impl Into<Element<'a, Message, Theme, Renderer>>,
    on_wheel: impl Fn(f32) -> Message + 'a,
) -> Wheel<'a, Message, Theme, Renderer> {
    Wheel { content: content.into(), on_wheel: Box::new(on_wheel) }
}

impl<'a, Message, Theme, Renderer> iced::advanced::Widget<Message, Theme, Renderer>
    for Wheel<'a, Message, Theme, Renderer>
where
    Renderer: iced::advanced::Renderer,
{
    fn size(&self) -> Size<Length> {
        self.content.as_widget().size()
    }

    fn size_hint(&self) -> Size<Length> {
        self.content.as_widget().size_hint()
    }

    fn layout(&mut self, tree: &mut Tree, renderer: &Renderer, limits: &layout::Limits) -> layout::Node {
        self.content.as_widget_mut().layout(&mut tree.children[0], renderer, limits)
    }

    fn draw(
        &self,
        tree: &Tree,
        renderer: &mut Renderer,
        theme: &Theme,
        style: &renderer::Style,
        layout: Layout<'_>,
        cursor: mouse::Cursor,
        viewport: &Rectangle,
    ) {
        self.content.as_widget().draw(&tree.children[0], renderer, theme, style, layout, cursor, viewport);
    }

    fn children(&self) -> Vec<Tree> {
        vec![Tree::new(&self.content)]
    }

    fn diff(&self, tree: &mut Tree) {
        tree.diff_children(std::slice::from_ref(&self.content));
    }

    fn operate(&mut self, tree: &mut Tree, layout: Layout<'_>, renderer: &Renderer, operation: &mut dyn Operation) {
        self.content.as_widget_mut().operate(&mut tree.children[0], layout, renderer, operation);
    }

    fn update(
        &mut self,
        tree: &mut Tree,
        event: &Event,
        layout: Layout<'_>,
        cursor: mouse::Cursor,
        renderer: &Renderer,
        clipboard: &mut dyn Clipboard,
        shell: &mut Shell<'_, Message>,
        viewport: &Rectangle,
    ) {
        if let Event::Mouse(mouse::Event::WheelScrolled { delta: mouse::ScrollDelta::Lines { y, .. } }) = event
            && *y != 0.0
            && cursor.is_over(layout.bounds())
        {
            shell.publish((self.on_wheel)(-*y * NOTCH));
            shell.capture_event();
            return;
        }
        self.content.as_widget_mut().update(
            &mut tree.children[0],
            event,
            layout,
            cursor,
            renderer,
            clipboard,
            shell,
            viewport,
        );
    }

    fn mouse_interaction(
        &self,
        tree: &Tree,
        layout: Layout<'_>,
        cursor: mouse::Cursor,
        viewport: &Rectangle,
        renderer: &Renderer,
    ) -> mouse::Interaction {
        self.content.as_widget().mouse_interaction(&tree.children[0], layout, cursor, viewport, renderer)
    }

    fn overlay<'b>(
        &'b mut self,
        tree: &'b mut Tree,
        layout: Layout<'b>,
        renderer: &Renderer,
        viewport: &Rectangle,
        translation: Vector,
    ) -> Option<overlay::Element<'b, Message, Theme, Renderer>> {
        self.content.as_widget_mut().overlay(&mut tree.children[0], layout, renderer, viewport, translation)
    }
}

impl<'a, Message, Theme, Renderer> From<Wheel<'a, Message, Theme, Renderer>> for Element<'a, Message, Theme, Renderer>
where
    Message: 'a,
    Theme: 'a,
    Renderer: iced::advanced::Renderer + 'a,
{
    fn from(wheel: Wheel<'a, Message, Theme, Renderer>) -> Self {
        Element::new(wheel)
    }
}

#[derive(Debug, Clone, Copy, Default, PartialEq)]
pub struct Glide {
    pub offset: f32,
    pub target: f32,
    pub limit: f32,
    pub moving: bool,
}

impl Glide {
    pub fn seen(&mut self, offset: f32, limit: f32) {
        self.limit = limit.max(0.0);
        if !self.moving {
            self.offset = offset;
            self.target = offset;
        }
    }

    pub fn push(&mut self, distance: f32) {
        let from = if self.moving { self.target } else { self.offset };
        self.target = (from + distance).clamp(0.0, self.limit);
        self.moving = (self.target - self.offset).abs() > 0.5;
    }

    pub fn step(&mut self, elapsed: Duration) -> AbsoluteOffset {
        let keep = 0.5_f32.powf(elapsed.as_secs_f32() / HALF_LIFE.as_secs_f32());
        self.offset = self.target + (self.offset - self.target) * keep;
        if (self.target - self.offset).abs() <= 0.5 {
            self.offset = self.target;
            self.moving = false;
        }
        AbsoluteOffset { x: 0.0, y: self.offset }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn glides_to_the_target_and_stops() {
        let mut glide = Glide::default();
        glide.seen(0.0, 500.0);
        glide.push(NOTCH);
        glide.push(NOTCH);
        assert!(glide.moving);
        assert_eq!(glide.target, 2.0 * NOTCH);
        let first = glide.step(Duration::from_millis(16)).y;
        assert!(first > 0.0 && first < 2.0 * NOTCH);
        for _ in 0..60 {
            glide.step(Duration::from_millis(16));
        }
        assert!(!glide.moving);
        assert_eq!(glide.offset, 2.0 * NOTCH);
    }

    #[test]
    fn stays_inside_the_page() {
        let mut glide = Glide::default();
        glide.seen(0.0, 100.0);
        glide.push(-NOTCH);
        assert!(!glide.moving);
        glide.push(10.0 * NOTCH);
        assert_eq!(glide.target, 100.0);
        glide.seen(40.0, 100.0);
        assert_eq!(glide.target, 100.0);
    }

    #[test]
    fn a_dragged_scrollbar_moves_the_start() {
        let mut glide = Glide::default();
        glide.seen(300.0, 800.0);
        glide.push(NOTCH);
        assert_eq!(glide.target, 300.0 + NOTCH);
    }
}
