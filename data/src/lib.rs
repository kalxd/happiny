#[cxx::bridge]
mod ffi {
	#[namespace = "XGData"]
	extern "Rust" {
		fn print_hello();
	}
}

fn print_hello() {
	println!("hello world");
}
