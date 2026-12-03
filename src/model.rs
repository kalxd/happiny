use crate::CellItem;

pub struct StaticCellItem {
	id: u64,
	name: &'static str,
	color: (u8, u8, u8),
	cmyk: (u8, u8, u8, u8),
	hex: &'static str,
	pinyin: &'static str,
}

impl StaticCellItem {
	pub fn toCellItem(self) -> CellItem {
		todo!()
	}
}
