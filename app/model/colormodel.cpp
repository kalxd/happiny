#include "./colormodel.hpp"
#include <gtkmm/expression.h>
#include <gtkmm/stringfilter.h>

Glib::RefPtr<Gtk::FilterListModel> create_filter_model(const Glib::RefPtr<Gio::ListStore<ColorTableModel>>& model) {
	const auto express =
		Gtk::ClosureExpression<Glib::ustring>::create([](const Glib::RefPtr<Glib::ObjectBase>& item) -> Glib::ustring {
			const auto model = std::dynamic_pointer_cast<ColorTableModel>(item);
			auto s = model->item.pinyin();
			return Glib::ustring(s.begin(), s.end());
		});

	const auto filter = Gtk::StringFilter::create(express);
	filter->set_match_mode(Gtk::StringFilter::MatchMode::SUBSTRING);
	return Gtk::FilterListModel::create(model, filter);
}
