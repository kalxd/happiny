#include "table.hpp"
#include <gtkmm/label.h>
#include <gtkmm/singleselection.h>
#include <gtkmm/columnviewcolumn.h>
#include <gtkmm/signallistitemfactory.h>
#include <memory>

Glib::RefPtr<ColorTableModel> make_color_model(const Glib::ustring&& name) {
	auto instance = new ColorTableModel { std::move(name) };
	return Glib::make_refptr_for_instance(instance);
}


Glib::RefPtr<Gtk::ColumnViewColumn> make_header_column(const Glib::ustring&& name) {
	auto factory = Gtk::SignalListItemFactory::create();
	factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem> item) {
		auto label = Gtk::make_managed<Gtk::Label>("");
		item->set_child(*label);
	});
	factory->signal_bind().connect([](const Glib::RefPtr<Gtk::ListItem> item) {
		auto model = std::dynamic_pointer_cast<ColorTableModel>(item->get_item());
		if (not model) {
			return ;
		}
		auto label = dynamic_cast<Gtk::Label*>(item->get_child());
		if (not label) {
			return ;
		}
		label->set_text(model->name);
	});
	return Gtk::ColumnViewColumn::create(name, factory);
}

Table::Table() {
	this->store->append(make_color_model("彩色"));
	this->store->append(make_color_model("黑白"));

	auto selection_model = Gtk::SingleSelection::create(this->store);
	this->column_view.set_model(selection_model);

	{
		auto col = make_header_column("名称");
		this->column_view.append_column(col);
	}
	{
		auto col = make_header_column("名字");
		this->column_view.append_column(col);
	}

	this->set_child(this->column_view);
}
