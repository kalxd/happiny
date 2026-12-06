use crate::CellItem;
use slint::{Color, SharedString};

pub struct StaticCellItem {
	pub id: i32,
	pub name: &'static str,
	pub rgb: Color,
	pub cmyk: &'static str,
	pub hex: &'static str,
	pub pinyin: &'static str,
}

impl StaticCellItem {
	pub fn to_cell_item(&self) -> CellItem {
		CellItem {
			id: self.id,
			name: self.name.into(),
			rgb: self.rgb,
			cmyk: self.cmyk.into(),
			hex: self.hex.into(),
			pinyin: self.pinyin.into(),
		}
	}
}

#[cfg(target_os = "linux")]
fn set_to_clipboard<S: AsRef<str>>(text: S) -> Result<(), arboard::Error> {
	use arboard::SetExtLinux;

	let mut clipboard = arboard::Clipboard::new()?;
	clipboard.set().wait().text(text.as_ref())
}

#[cfg(not(target_os = "linux"))]
fn set_to_clipboard<S: AsRef<str>>(text: S) -> Result<(), arboard::Error> {
	let mut clipboard = arboard::Clipboard::new()?;
	clipboard.set_text(text.as_ref())
}

pub fn text_to_clipboard(text: SharedString) {
	cfg_select! {
		unix => {
			std::thread::spawn(move || {
				if let Err(e) = set_to_clipboard(text) {
					eprintln!("{e}");
				}
			});
		},
		_ => {
			if let Err(e) = set_to_clipboard(text) {
				eprintln!("{e}");
			}
		}
	}
}
