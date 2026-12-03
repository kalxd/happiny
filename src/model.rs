use crate::CellItem;
use slint::Color;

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

pub fn text_to_clipboard<S: AsRef<str>>(text: S) -> Result<(), arboard::Error> {
	let mut clipbard = arboard::Clipboard::new()?;
	clipbard.set_text(text.as_ref())
}
