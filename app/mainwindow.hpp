#include "table.hpp"
#include "searchbar.hpp"
#include <gtkmm/applicationwindow.h>

class MainWindow: public Gtk::ApplicationWindow {
private:
	Table table {};
	SearchBar search_bar {};

	void setup_css();
public:
	explicit MainWindow();
	~MainWindow() = default;
};
