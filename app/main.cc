#include <gtkmm.h>
#include <lib.rs.h>

class MyWindow : public Gtk::Window {
public:
	MyWindow() {
		this->set_title("一个明显示的好例子。");
		this->set_default_size(200, 200);
	}
};

int main(int argc, char* argv[]) {
	XGData::print_hello();

	auto app = Gtk::Application::create("xgley.app.happiny");
	return app->make_window_and_run<MyWindow>(argc, argv);
}
