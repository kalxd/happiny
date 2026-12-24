#include "table.hpp"
#include "glibmm/refptr.h"
#include "gtkmm/enums.h"
#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/singleselection.h>
#include <gtkmm/columnviewcolumn.h>
#include <gtkmm/signallistitemfactory.h>
#include <gtkmm/cssprovider.h>
#include <gtkmm/stylecontext.h>
#include <memory>
#include <iostream>

Glib::RefPtr<Gtk::ColumnViewColumn> make_header_column(const Glib::ustring&& name) {
	auto factory = Gtk::SignalListItemFactory::create();
	factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem> item) {
		auto label = Gtk::make_managed<Gtk::Label>("");
		item->set_child(*label);
	});
	factory->signal_bind().connect([](const Glib::RefPtr<Gtk::ListItem> item) {
		auto model = std::dynamic_pointer_cast<ColorTableModel>(item->get_item());
		auto label = dynamic_cast<Gtk::Label*>(item->get_child());
		auto name = model->item->name();
		label->set_text(model->item->name());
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
		auto col = make_header_column("名称");
		this->column_view.append_column(col);
	}
	{
		auto col = make_color_Column("颜色");
		this->column_view.append_column(col);
	}

	this->set_child(this->column_view);
}

void Table::setup_store() {
	auto models = XGData::get_models();
	for (const auto model : models) {
		auto model_ptr = new ColorTableModel { model };
		this->store->append(Glib::make_refptr_for_instance(model_ptr));
	}
}
