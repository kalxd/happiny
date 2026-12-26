#include "table.hpp"
#include "glibmm/ustring.h"
#include "model/colormodel.hpp"
#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/singleselection.h>
#include <gtkmm/columnviewcolumn.h>
#include <gtkmm/signallistitemfactory.h>
#include <memory>
#include <concepts>
#include <string>

Glib::ustring to_ustring(const rust::Str& input) {
	return Glib::ustring(input.begin(), input.end());
}

template <typename F>
concept ModelFieldString = requires(F f, const XGData::ColorItem& item) {
{ f(item) } -> std::same_as<Glib::ustring>;
};

template <ModelFieldString F>
Glib::RefPtr<Gtk::ColumnViewColumn> make_header_column(const Glib::ustring&& name, F f) {
	auto factory = Gtk::SignalListItemFactory::create();
	factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem> item) {
		auto label = Gtk::make_managed<Gtk::Label>("");
		item->set_child(*label);
	});
	factory->signal_bind().connect([f](const Glib::RefPtr<Gtk::ListItem> item) {
		auto model = std::dynamic_pointer_cast<ColorTableModel>(item->get_item());
		auto label = dynamic_cast<Gtk::Label*>(item->get_child());
		auto s = f(model->item);
		label->set_text(s);
	});
	return Gtk::ColumnViewColumn::create(name, factory);
}

Glib::RefPtr<Gtk::ColumnViewColumn> make_color_Column(const Glib::ustring&& name) {
	auto factory = Gtk::SignalListItemFactory::create();
	factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem> item) {
		auto box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL);
		item->set_child(*box);
	});
	factory->signal_bind().connect([](const Glib::RefPtr<Gtk::ListItem> item) {
		auto box = dynamic_cast<Gtk::Box*>(item->get_child());
		box->add_css_class("color-id-1");
		box->get_parent()->add_css_class("thin");
	});
	return Gtk::ColumnViewColumn::create(name, factory);
}

Table::Table() {
	this->setup_store();

	this->filter_model = create_filter_model(this->store);
	auto selection_model = Gtk::SingleSelection::create(this->store);
	this->column_view.set_model(selection_model);

	{
		auto col = make_header_column("编号", [](auto& item) {
			const auto id= item.id();
			return to_ustring(std::to_string(id));
		});
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("名称", [](auto& item) {
			return to_ustring(item.name());
		});
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("拼音", [](auto& item) {
			return to_ustring(item.pinyin());
		});
		this->column_view.append_column(col);
	}
 	{
		auto col = make_color_Column("颜色");
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("RGB", [](auto& item) {
			return to_ustring(item.rgb());
		});
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("CMYK", [](auto& item) {
			return to_ustring(item.cmyk());
		});
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("HEX", [](auto& item) {
			return to_ustring(item.hex());
		});
		this->column_view.append_column(col);
	}

	this->set_child(this->column_view);
}

void Table::setup_store() {
	auto models = XGData::get_models();
	for (const auto& model : models) {
		auto model_ptr = new ColorTableModel { model };
		this->store->append(Glib::make_refptr_for_instance(model_ptr));
	}
}
