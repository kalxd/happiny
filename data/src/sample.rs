use crate::model::ColorItem;

pub static COLOR_ITEMS: [ColorItem; 1] = [ColorItem {
	id: 1,
	name: "乳白",
	pinyin: "rubai",
	hex: "#f9f4dc",
	cmyk: "cmyk(4, 5, 18, 0)",
	rgb: "rgb(100, 100, 100)",
}];

pub static COLOR_CSS: &str = r#"
.thin {
padding: 0;
}
.color-id-1 {
background-color: rgb(250, 100, 100);
}"#;
