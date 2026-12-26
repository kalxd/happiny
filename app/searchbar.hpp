#include <gtkmm/searchbar.h>
#include <gtkmm/searchentry.h>

class SearchBar: public Gtk::SearchBar {
private:
	Gtk::SearchEntry entry;

public:
	explicit SearchBar();
	~SearchBar() = default;
};
