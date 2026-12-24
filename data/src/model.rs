#[derive(Debug)]
pub struct Rgb(u8, u8, u8);

impl Rgb {
	pub(crate) const fn new(red: u8, green: u8, blue: u8) -> Self {
		Self(red, green, blue)
	}
}

#[derive(Debug)]
pub(crate) struct ColorItem {
	pub id: i32,
	pub name: &'static str,
	pub pinyin: &'static str,
	pub hex: &'static str,
	pub cmyk: &'static str,
	pub rgb: Rgb,
}

impl ColorItem {
	pub(crate) fn name(&self) -> &'static str {
		self.name
	}
}
