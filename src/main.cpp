#include "app/Launcher.hpp"
#include "output/FileRenderer.hpp"
#include "input/ConsoleKeyReader.hpp"

int main() {
	ConsoleKeyReader keys;
	Launcher<FileRenderer> launcher(keys);
	launcher.run();
	return 0;
}
