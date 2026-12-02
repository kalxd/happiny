use crate::{AppState, MainWindow};
use slint::{ComponentHandle, Global, Weak};

pub struct AppModel(Weak<AppState<'static>>);

impl AppModel {
	pub fn new(window: &MainWindow) -> Self {
		let app = window.global::<AppState>().as_weak();

		Self(app)
	}
}
