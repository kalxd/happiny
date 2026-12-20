#include "mainwindow.hpp"

int main(int argc, char* argv[]) {
	auto app = Gtk::Application::create("xgley.app.happiny");
	return app->make_window_and_run<MainWindow>(argc, argv);
}
