#include "operation.h"

double operationApply(Operation *operation) {
	return opration->operator == NULL ? 0.0 : \
	operation->operation(operation->left, operation->right);
}

double Plus(double left, double right) {
	return left + right;
}

double Minus(double left, double right) {
	return left - right;
}

double Multiply(double left, double right) {
	return left * right;
}

double Divide(double left, double right) {
	return right == 0.0 ? 0 : left / right;
}