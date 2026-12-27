#include "mainwindow.hpp"
#include "table.hpp"

#include <glibmm/bytes.h>
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/cssprovider.h>
#include <gtkmm/styleprovider.h>
#include <lib.rs.h>

void MainWindow::setup_css() {
	auto css_str = XGData::get_color_css();
	auto provider = Gtk::CssProvider::create();
	auto css_bytes = Glib::Bytes::create(css_str.data(), css_str.size());
	provider->load_from_bytes(css_bytes);
	Gtk::StyleProvider::add_provider_for_display(this->get_display(), provider, GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
}

MainWindow::MainWindow() {
	this->setup_css();

	this->set_title("中国传统色色卡");
	this->set_default_size(800, 600);

	auto main_layout = Gtk::Box { Gtk::Orientation::VERTICAL };

	main_layout.append(this->search_bar);
	this->search_bar.set_key_capture_widget(*this);

	this->table.set_vexpand(true);
	main_layout.append(this->table);
	this->set_child(main_layout);

	this->search_bar.entry.signal_search_changed().connect([this]() {
		const auto word = this->search_bar.entry.get_text();
		const auto trimmed_word = std::string(word);

		if (word.empty()) {
			this->table.clear_search();
		}
		else {
			this->table.set_search(word);
		}
	});
}
