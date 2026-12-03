use crate::sample::CELL_ITEMS;
use crate::{AppState, MainWindow};
use slint::{ComponentHandle, Global, ModelRc, Weak};

pub struct AppModel(Weak<AppState<'static>>);

impl AppModel {
	pub fn new(window: &MainWindow) -> Self {
		let app = window.global::<AppState>();

		let xs = CELL_ITEMS.map(|item| item.toCellItem());
		app.set_colors(ModelRc::from(xs));

		let app = app.as_weak();
		Self(app)
	}
}
