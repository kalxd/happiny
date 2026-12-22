#include "mainwindow.hpp"
#include "table.hpp"
#include <gtkmm/box.h>
#include <gtkmm/button.h>

MainWindow::MainWindow() {
	this->set_title("中国传统色色卡");
	this->set_default_size(800, 600);

	auto main_layout = Gtk::Box { Gtk::Orientation::VERTICAL };
	Gtk::Button button;
	main_layout.append(button);

	auto table = Table {};
	main_layout.append(table);
	this->set_child(main_layout);
}

MainWindow::~MainWindow() {}
