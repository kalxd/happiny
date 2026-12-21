#include <glibmm/ustring.h>
#include <glibmm/object.h>
#include <gtkmm/liststore.h>
#include <gtkmm/columnview.h>
#include <gtkmm/scrolledwindow.h>

class ColorTableModel: public Glib::Object {
private:
	Glib::ustring name;

public:
	explicit ColorTableModel(Glib::ustring&& name) : name(std::move(name)) {}
	~ColorTableModel() {}
};

class Table: public Gtk::ScrolledWindow {
};
