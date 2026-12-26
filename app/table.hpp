#ifndef XGAPP_TABLE_H
#define XGAPP_TABLE_H

#include "./model/colormodel.hpp"
#include <gtkmm/columnview.h>
#include <gtkmm/scrolledwindow.h>
#include <gtkmm/filterlistmodel.h>
#include <gtkmm/stringfilter.h>
#include <gtkmm/singleselection.h>

class Table: public Gtk::ScrolledWindow {
private:
	Glib::RefPtr<Gio::ListStore<ColorTableModel>> store = Gio::ListStore<ColorTableModel>::create();
	Glib::RefPtr<Gtk::StringFilter> string_filter;
	Glib::RefPtr<Gtk::FilterListModel> filter_model;
	Glib::RefPtr<Gtk::SingleSelection> selection_model;
	Gtk::ColumnView column_view;

	void setup_store();
	void setup_gui();
public:
	explicit Table();
	~Table() = default;

	void set_search(const Glib::ustring& word);
	void clear_search();
};

#endif
