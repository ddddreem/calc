#include "unit_test.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

UiContext *u_test_context;

static void DisplayTextToBuffer(char *text) {
  sprintf(u_test_context->text_displayer, text);
}

static void initUTest() {
	char *const k_output_buffer = malloc(MAX_CHAR + 1);
	
	u_test_context = malloc(sizeof(UiContext));
	u_test_context->text_displayer = k_output_buffer;
	u_test_context->calc_context = createCalcContext();
	u_test_context->calc_context->display_text = displayTextWithFile;
}

static void uTestMain() {
	File *test_file = fopen("./case.txt", "r");
	if(test_file){
		char output_result[MAX_CHAR + 1];
		char key;
		while(fscanf(test_file, " %c,%s", &key, output_result) != EOF){
			if(handleInput(u_test_context, &key)) {
				if(strcmp(k_output_buffer, output_result)){
					printf("Input [%c]: Output: %s, OK\n", key, output_result);
				} else {
					printf("Input [%c]: Output: %s, Expect: %s, Error\n", key, output_result, k_output_buffer);
					exit(-1);
				}
			}
		}
		fclose(test_file)
	} else {
		perror("open case file");
	}
}

static void destroyUTest() {
	free(k_output_buffer);
	destoryCalcContext(&ui_context->calc_context);
	free(ui_context);
	ui_context = NULL;

int runUnitTest(int argc, char *argv[]) {
	initUTest();
	uTestMain();
	destroyUTest();
	return 0;
}