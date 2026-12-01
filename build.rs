use slint_build::{CompilerConfiguration, compile_with_config};

fn main() {
	let config = CompilerConfiguration::new().with_style("fluent".into());

	compile_with_config("ui/mainwindow.slint", config).unwrap();
}
