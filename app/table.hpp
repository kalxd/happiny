#ifndef XGAPP_TABLE_H
#define XGAPP_TABLE_H

#include <giomm/liststore.h>
#include <glibmm/ustring.h>
#include <glibmm/object.h>
#include <gtkmm/liststore.h>
#include <gtkmm/columnview.h>
#include <gtkmm/scrolledwindow.h>

class ColorTableModel: public Glib::Object {
public:
	Glib::ustring name;

	explicit ColorTableModel(const Glib::ustring&& name) : name(std::move(name)) {}
	~ColorTableModel() {}
};

class Table: public Gtk::ScrolledWindow {
private:
	Glib::RefPtr<Gio::ListStore<ColorTableModel>> store = Gio::ListStore<ColorTableModel>::create();
	Gtk::ColumnView column_view;

public:
	explicit Table();
	~Table() = default;
};

#endif
