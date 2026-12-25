#[derive(Debug)]
pub(crate) struct ColorItem {
	pub id: i32,
	pub name: &'static str,
	pub pinyin: &'static str,
	pub hex: &'static str,
	pub cmyk: &'static str,
	pub rgb: &'static str,
}

impl ColorItem {
	pub(crate) fn id(&self) -> i32 {
		self.id
	}

	pub(crate) fn name(&self) -> &'static str {
		self.name
	}

	pub(crate) fn pinyin(&self) -> &'static str {
		self.pinyin
	}

	pub(crate) fn hex(&self) -> &'static str {
		self.hex
	}

	pub(crate) fn cmyk(&self) -> &'static str {
		self.cmyk
	}

	pub(crate) fn rgb(&self) -> &'static str {
		self.rgb
	}
}
