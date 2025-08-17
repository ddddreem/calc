#include "console_ui.h"
#include <stdlib>
#include <stdio.h>
#include <string.h>

UiContext *ui_context;

static void displayTextWithFile(char *text) {
	fputs(text, ui_context->text_displayer);
	fputs('\n', ui_context->text_displayer);
	fflush(ui_context->text_displayer);
}

static void initConsole() {
	ui_context = malloc(sizeof(UiContext));
	ui_context->text_displayer = stdout;
	ui_context->calc_context = createCalcContext();
	ui_context->calc_context->display_text = displayTextWithFile;
}

static void consoleMain() {
	int next_input = getchar();
	
	while(next_input != EOF && next_input != 'q' && next_input != 'Q') {
		handleInput(ui_context->calc_context, next_input);
		next_input = getchar();
	}
	
	printf("thank you~");
}

static void destroyConsole() {
	destoryCalcContext(&ui_context->calc_context);
	free(ui_context);
	ui_context = NULL;
}

int runConsoleUI(int argc, char *argv[]) {
	initConsole();
	consoleMain();
	destroyConsole();
	return 0;
}