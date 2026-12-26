#ifndef XGAPP_TABLE_H
#define XGAPP_TABLE_H

#include "./model/colormodel.hpp"
#include <gtkmm/columnview.h>
#include <gtkmm/scrolledwindow.h>
#include <gtkmm/filterlistmodel.h>

class Table: public Gtk::ScrolledWindow {
private:
	Glib::RefPtr<Gio::ListStore<ColorTableModel>> store = Gio::ListStore<ColorTableModel>::create();
	Glib::RefPtr<Gtk::FilterListModel> filter_model;
	Gtk::ColumnView column_view;

	void setup_store();
public:
	explicit Table();
	~Table() = default;
};

#endif
