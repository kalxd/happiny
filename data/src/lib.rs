mod model;
mod sample;

use model::ColorItem;

#[cxx::bridge]
mod ffi {
	#[namespace = "XGData"]
	extern "Rust" {
		type ColorItem;

		fn get_models() -> &'static [ColorItem];

		fn id(self: &ColorItem) -> i32;
		fn name(self: &ColorItem) -> &'static str;
		fn pinyin(self: &ColorItem) -> &'static str;
		fn hex(self: &ColorItem) -> &'static str;
		fn cmyk(self: &ColorItem) -> &'static str;
		fn rgb(self: &ColorItem) -> &'static str;
	}
}

fn get_models() -> &'static [ColorItem] {
	&sample::COLOR_ITEMS
}
