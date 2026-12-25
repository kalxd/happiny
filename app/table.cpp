#include "table.hpp"
#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/singleselection.h>
#include <gtkmm/columnviewcolumn.h>
#include <gtkmm/signallistitemfactory.h>
#include <gtkmm/cssprovider.h>
#include <gtkmm/stylecontext.h>
#include <lib.rs.h>
#include <memory>
#include <concepts>

template <typename F>
concept ModelFieldString = requires(F f, const XGData::ColorItem& item) {
{ f(item) } -> std::same_as<rust::Str>;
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
		label->set_text(Glib::ustring(s.begin(), s.end()));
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
		box->add_css_class("sb");
		box->get_parent()->add_css_class("thin");
	});
	return Gtk::ColumnViewColumn::create(name, factory);
}

Table::Table() {
	auto provider = Gtk::CssProvider::create();
	provider->load_from_string(".thin { padding: 0; }");
	provider->load_from_string(".sb { background-color: rgb(20, 20, 200); }");
	Gtk::StyleContext::add_provider_for_display(this->get_display(), provider, GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

	this->setup_store();

	auto selection_model = Gtk::SingleSelection::create(this->store);
	this->column_view.set_model(selection_model);

	{
		auto col = make_header_column("名称", [](auto& item) {
			return item.name();
		});
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("拼音", [](auto& item) {
			return item.pinyin();
		});
		this->column_view.append_column(col);
	}
 	{
		auto col = make_color_Column("颜色");
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("RGB", [](auto& item) {
			return item.rgb();
		});
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("CMYK", [](auto& item) {
			return item.cmyk();
		});
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("HEX", [](auto& item) {
			return item.hex();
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
