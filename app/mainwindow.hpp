#include "table.hpp"
#include <gtkmm/applicationwindow.h>

class MainWindow: public Gtk::ApplicationWindow {
private:
	Table table {};

	void setup_css();
public:
	explicit MainWindow();
	~MainWindow() = default;
};
