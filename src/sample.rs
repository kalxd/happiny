use crate::model::StaticCellItem;
use slint::Color;

pub const CELL_ITEMS: [StaticCellItem; 1] = [StaticCellItem {
	id: 10,
	name: "ssf",
	pinyin: "ss",
	rgb: Color::from_rgb_u8(10, 10, 10),
	cmyk: "cmyk(1, 2, 3, 4)",
	hex: "#sb",
}];
