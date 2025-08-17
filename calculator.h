#ifndef __CALCULATOR_H__
#define __CALCULATOR_H__

#include "operation.h"

#define MAX_CHAR 13

typedef struct {
	char input_buffer[MAX_CHAR + 1];
	unsigned int input_buffer_position;
	double result;
	
	Operation previous_operator;
	Operation current_operator;
	
	void (*display_text)(char *);
} CalcContext;

int handleInput(CalcContext *CalcContext, char *input_value);

CalcContext *createCalcContext();

void destoryCalcContext(CalcContext **p_calc_context);

#endif // __CALCULATOR_H__