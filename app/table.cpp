#include "table.hpp"
#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/signallistitemfactory.h>
#include <gtkmm/gestureclick.h>
#include <memory>
#include <concepts>
#include <string>
#include <format>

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
	factory->signal_setup().connect([f](const Glib::RefPtr<Gtk::ListItem> item) {
		auto cell_layout = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL);

		auto label = Gtk::make_managed<Gtk::Label>("");
		cell_layout->append(*label);

		auto gesture = Gtk::GestureClick::create();
		gesture->signal_pressed().connect([f, item, cell_layout](int, double, double) {
			auto clipboard = cell_layout->get_clipboard();
			const auto model = std::dynamic_pointer_cast<ColorTableModel>(item->get_item());
			const auto s = f(model->item);
			clipboard->set_text(s);
		});
		cell_layout->add_controller(gesture);
		item->set_child(*cell_layout);
	});
	factory->signal_bind().connect([f](const Glib::RefPtr<Gtk::ListItem> item) {
		auto model = std::dynamic_pointer_cast<ColorTableModel>(item->get_item());
		auto cell_layout = dynamic_cast<Gtk::Box*>(item->get_child());
		auto label = dynamic_cast<Gtk::Label*>(cell_layout->get_first_child());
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
		auto model = std::dynamic_pointer_cast<ColorTableModel>(item->get_item());
		const auto id = model->item.id();
		const auto kls = std::format("color-id-{}", id);
		box->add_css_class(kls);
		box->get_parent()->add_css_class("thin");
	});
	return Gtk::ColumnViewColumn::create(name, factory);
}

Table::Table() {
	this->setup_store();

	const auto express =
		Gtk::ClosureExpression<Glib::ustring>::create([](const Glib::RefPtr<Glib::ObjectBase>& item) -> Glib::ustring {
			const auto model = std::dynamic_pointer_cast<ColorTableModel>(item);
			const auto s = model->item.pinyin();
			auto result = Glib::ustring(s.begin(), s.end());
			return result;
		});
	this->string_filter = Gtk::StringFilter::create(express);
	this->filter_model = Gtk::FilterListModel::create(this->store, this->string_filter);
	this->selection_model = Gtk::SingleSelection::create(this->store);
	this->column_view.set_model(this->selection_model);

	this->setup_gui();
}

void Table::setup_store() {
	auto models = XGData::get_models();
	for (const auto& model : models) {
		auto model_ptr = new ColorTableModel { model };
		this->store->append(Glib::make_refptr_for_instance(model_ptr));
	}
}

void Table::setup_gui() {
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

void Table::set_search(const Glib::ustring& word) {
	this->string_filter->set_search(word);
	this->selection_model->set_model(this->filter_model);
}

void Table::clear_search() {
	this->selection_model->set_model(this->store);
}
