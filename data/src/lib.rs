mod model;
mod sample;

use model::ColorItem;

#[cxx::bridge]
mod ffi {
	#[namespace = "XGData"]
	extern "Rust" {
		type ColorItem;

		fn get_models() -> &'static [ColorItem];

		fn name(self: &ColorItem) -> &'static str;
	}
}

fn get_models() -> &'static [ColorItem] {
	&sample::COLOR_ITEMS
}
