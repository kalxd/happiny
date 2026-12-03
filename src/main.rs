slint::include_modules!();

mod app;
mod model;
mod sample;

fn main() -> Result<(), slint::PlatformError> {
	let mainwindow = MainWindow::new()?;

	app::App::new(&mainwindow).setup();

	mainwindow.run()?;

	Ok(())
}
