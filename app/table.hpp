#ifndef XGAPP_TABLE_H
#define XGAPP_TABLE_H

#include "lib.rs.h"
#include <giomm/liststore.h>
#include <glibmm/ustring.h>
#include <glibmm/object.h>
#include <gtkmm/liststore.h>
#include <gtkmm/columnview.h>
#include <gtkmm/scrolledwindow.h>

class ColorTableModel: public Glib::Object {
public:
	const XGData::ColorItem* const item;

	explicit ColorTableModel(const XGData::ColorItem* const item) : item(item) {}
	~ColorTableModel() = default;
};

class Table: public Gtk::ScrolledWindow {
private:
	Glib::RefPtr<Gio::ListStore<ColorTableModel>> store = Gio::ListStore<ColorTableModel>::create();
	Gtk::ColumnView column_view;

	void setup_store();
public:
	explicit Table();
	~Table() = default;
};

#endif
