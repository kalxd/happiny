#include "searchbar.hpp"

SearchBar::SearchBar() {
	this->entry = Gtk::SearchEntry {};
	this->entry.set_placeholder_text("搜索拼音");
	this->entry.set_search_delay(200);

	this->connect_entry(this->entry);
	this->set_show_close_button(true);
	this->set_child(this->entry);
}
