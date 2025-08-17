#ifndef __UI_H__
#define __UI_H__

#include "calculator.h"

typedef struct {
	void *text_displayer;
	CalcContext *calc_context;
} UiContext;

#endif // __UI_H__