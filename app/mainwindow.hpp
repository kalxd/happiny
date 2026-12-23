#include <gtkmm/applicationwindow.h>
#include "table.hpp"

class MainWindow: public Gtk::ApplicationWindow {
private:
	Table table {};
public:
	explicit MainWindow();
	~MainWindow() = default;
};
