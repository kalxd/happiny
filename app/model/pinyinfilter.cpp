#include "./pinyinfilter.hpp"
#include "colormodel.hpp"
#include <gtkmm/expression.h>
#include <gtkmm/stringfilter.h>
#include <memory>

PinyinFilter::PinyinFilter(const ColorTableModel& model) {
	const auto express =
		Gtk::ClosureExpression<Glib::ustring>::create([](const Glib::RefPtr<Glib::ObjectBase>& item) {
			const auto model = std::dynamic_pointer_cast<ColorTableModel>(item);
			return model->item.pinyin();
		});

	const auto filter = Gtk::StringFilter::create(express);

}
