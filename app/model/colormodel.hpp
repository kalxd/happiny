#ifndef XGAPP_MODEL_COLOR_MODEL
#define XGAPP_MODEL_COLOR_MODEL

#include <lib.rs.h>
#include <giomm/liststore.h>
#include <gtkmm/filterlistmodel.h>

class ColorTableModel: public Glib::Object {
public:
	const XGData::ColorItem& item;

	explicit ColorTableModel(const XGData::ColorItem& item) : item(item) {}
	~ColorTableModel() = default;
};

Glib::RefPtr<Gtk::FilterListModel> create_filter_model(const Glib::RefPtr<Gio::ListStore<ColorTableModel>>& model);

#endif
