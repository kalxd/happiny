slint::include_modules!();

fn main() -> Result<(), slint::PlatformError> {
	let mainwindow = MainWindow::new()?;
	mainwindow.run()?;

	Ok(())
}
