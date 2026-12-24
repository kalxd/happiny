mod model;
mod sample;

use model::ColorItem;

#[cxx::bridge]
mod ffi {
	#[namespace = "XGData"]
	extern "Rust" {
		type ColorItem;

		fn get_models() -> Vec<ColorItem>;
	}
}

fn get_models() -> Vec<ColorItem> {
	sample::COLOR_ITEMS.into_iter().collect()
}
