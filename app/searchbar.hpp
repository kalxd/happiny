#include <gtkmm/searchbar.h>
#include <gtkmm/searchentry.h>

class SearchBar: public Gtk::SearchBar {
public:
	Gtk::SearchEntry entry;
	explicit SearchBar();
	~SearchBar() = default;
};
