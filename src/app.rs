use crate::model::text_to_clipboard;
use crate::sample::CELL_ITEMS;
use crate::{AppState, CellItem, MainWindow};
use slint::{ComponentHandle, Global, ModelRc, Weak};

#[derive(Clone)]
struct AppModel(Weak<AppState<'static>>);

impl AppModel {
	fn set_colors(&self, colors: &[CellItem]) {
		if let Some(ptr) = self.0.upgrade() {
			ptr.set_colors(ModelRc::from(colors));
		}
	}

	fn load_all(&self) {
		let xs = CELL_ITEMS.map(|item| item.to_cell_item());
		self.set_colors(&xs);
	}

	fn load_filterd(&self, word: &str) {
		let xs = CELL_ITEMS
			.iter()
			.filter(|item| item.pinyin.contains(word))
			.map(|item| item.to_cell_item())
			.collect::<Vec<_>>();
		self.set_colors(&xs);
	}
}

pub struct App<'a> {
	app: AppState<'a>,
	weak_app: AppModel,
}

impl<'a> App<'a> {
	pub fn new(window: &'a MainWindow) -> Self {
		let app = window.global::<AppState>();
		let weak_app = AppModel(app.as_weak());
		Self { app, weak_app }
	}

	pub fn setup(&self) {
		self.app.on_start_search({
			let weak_app = self.weak_app.clone();
			move |text| {
				let text = text.trim();
				if text.is_empty() {
					weak_app.load_all();
				} else {
					weak_app.load_filterd(text);
				}
			}
		});

		self.app.on_copy_to_clipboard(|text| {
			if let Err(err) = text_to_clipboard(text) {
				eprintln!("{err}");
			}
		});

		self.weak_app.load_all();
	}
}
