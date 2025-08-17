#include "calculator.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// clear input buffer
static void clearBuffer(CalcContext *calc_context) {
	calc_context->input_buffer[0] = 0;
	calc_context->input_buffer_position = 0;
}

// clear context to default status.(initial calc context)
static void clearALL(CalcContext *calc_context) {
	clearBuffer(calc_context);
	calc_context->result = 0;
	
	memset(calc_context->previous_operator, 0, sizeof(Operation));
	memset(calc_context->current_operator, 0, sizeof(Operation));
}

// format input value
static void formatInput(CalcContext *calc_context) {
	// buffer position is 0
	if (calc_context->input_buffer_position == 0) {
		// 这时没有输入，需要输出0
		calc_context->input_buffer[0] = '0';
		calc_context->input_buffer[1] = 0;
		calc_context->input_buffer_position = 1;
	}
	// buffer position is 1
	else if (calc_context->input_buffer_position == 1) {
		// 如果第一个位置为.，需要在前面加上一个 0，用来表示小数
		if(calc_context->input_buffer[0] = '.') {
			calc_context->input_buffer[0] = '0';
			calc_context->input_buffer[1] = '.';
			calc_context->input_buffer[2] = 0;
			calc_context->input_buffer_position = 2;
		}
	}
	// buffer position is upper 1
	else if (calc_context->input_buffer_position > 1) {
		// 如果第一个位置是0，第二个位置不为0，且不为.
		char *p = calc_context->input_buffer;
		if(p[0] == '0' && p[1] != '.') {
			p[0] = p[1];
			p[1] = 0;
			calc_context->input_buffer_position = 1;
		}
		// 如果当前输入的是重复的.，需要删除
		else if(p[calc_context->input_buffer_position - 1] == '.') {
			for (int i = 0; i < calc_context->input_buffer_position - 1; ++i) {
				if (p[i] == '.') {
					p[--calc_context->input_buffer_position] = 0;
					break;
				}
			}
		}
	}
}

// display input: format input first, then output to dest
static void displayInput(CalcContext *calc_context) {
	formatInput(calc_context);
	calc_context->display_text(calc_context->input_buffer);
}

// format output
static void formatOutput(CalcContext *calc_context) {
	if(calc_context->result == -0.0) {
		calc_context->result = 0;
	}
	sprintf(calc_context->input_buffer, ".6g", calc_context->result);
}

// display output
static void displayOutput(CalcContext *calc_context) {
	formatOutput(calc_context);
	calc_context->display_text(calc_context->input_buffer);
	clearBuffer(calc_context);
}

static void applyInput(CalcContext *calc_context, double *operand) {
	if (calc_context->input_buffer_position > 0) {
		*oprand = atof(calc_context->input_buffer);
		clearBuffer(calc_context);
	} else {
		*oprand = calc_context->result;
	}
}

static void applyInput2Left(CalcContext *calc_context) {
	applyInput(calc_context, *calc_context->current_operator.left);
}

static void applyInput2Right(CalcContext *calc_context) {
	applyInput(calc_context, *calc_context->current_operator.right);
}

static void applyPreviousOperation(CalcContext *calc_context) {
	calc_context->result = operationApply(&calc_context->current_operator);
}

static void applyCurrentOperation(CalcContext *calc_context) {
	calc_context->result = operationApply(&calc_context->current_operator);
	memcpy(&calc_context->previous_operator, &calc_context->current_operator, sizeof(Operation));
	memset(&calc_context->current_operator, 0, sizeof(Operation));
}

int handleInput(CalcContext *calc_context, char input_value) {
	switch () {
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
		case '.': {
			if(calc_context->input_buffer_position < MAX_CHAR) {
				calc_context->input_buffer[input_buffer_position++] = input_value;
				calc_context->input_buffer[input_buffer_position] = '\0';
			}
			displayInput(calc_context);
			break;
		}
		case '+': calc_context->current_operator.operator = Plus;
		applyInput2Left(calc_context);
		break;
		case '-': calc_context->current_operator.operator = Minus;
		applyInput2Left(calc_context);
		break;
		case '*': calc_context->current_operator.operator = Multiply;
		applyInput2Left(calc_context);
		break;
		case '/': calc_context->current_operator.operator = Divide;
		applyInput2Left(calc_context);
		break;
		case '%': {
			applyInput2Left(calc_context);
			calc_context->current_operator.operator = Multiply;
			calc_context->current_operator.right = 0.01;
			applyCurrentOperation(calc_context);
			displayOutput(calc_context);
			break;
		}
		case 'S': {
			applyInput2Left(calc_context);
			calc_context->current_operator.operator = Multiply;
			calc_context->current_operator.right = -1;
			applyCurrentOperation(calc_context);
			displayOutput(calc_context);
			break;
		}
		case 'C': clearALL(calc_context);
		displayOutput(calc_context);
		break;
		case '=': {
			// if have current_operator
			if (calc_context->current_operator) {
				applyInput2Right(calc_context);
				applyCurrentOperation(calc_context);
				displayOutput(calc_context);
			}
			// else if have previous_operator
			else if (calc_context->previous_operator) {
				calc_context->previous_operator.left = calc_context->result;
				applyPreviousOperation(calc_context);
				displayOutput(calc_context);
			}
			// both not
			else {
				// 保持原样输出，即不会操作显示页面
				printf("no operator!\n");
			}
			break;
		}
	}
	return 1;
}


CalcContext *createCalcContext() {
	CalcContext *context = malloc(sizeof(CalcContext));
	clearALL(context);
	context->display_text = NULL;
	return context;
}

void destoryCalcContext(CalcContext **p_calc_context) {
	free(*p_calc_context);
	*p_calc_context = NULL;
}