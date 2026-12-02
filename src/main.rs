slint::include_modules!();

mod app;
mod model;

fn main() -> Result<(), slint::PlatformError> {
	let mainwindow = MainWindow::new()?;
	mainwindow.run()?;

	Ok(())
}
