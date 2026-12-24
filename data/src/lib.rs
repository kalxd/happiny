mod model;
mod sample;

use model::ColorItem;

#[cxx::bridge]
mod ffi {
	#[namespace = "XGData"]
	extern "Rust" {
		type ColorItem;

		fn get_models() -> [*const ColorItem; 1];

		fn name(self: &ColorItem) -> &'static str;
	}
}

fn get_models() -> [*const ColorItem; 1] {
	sample::COLOR_ITEMS.map(|item| &item as *const ColorItem)
}
