#include "console_ui.h"
#include "unit_test.h"

int main(int argc, char *argv[]) {
	if(argc > 1) {
		if(argv[1] == "console") {
			runConsoleUI(argc, argv);
		} else if (argv[1] == "utest") {
			runUnitTest(argc, argv);
		}
	}
	return runGtkUi(argc, argv);
}