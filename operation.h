#ifndef __OPERTION_H__
#define __OPRATION_H__

typedef struct {
	double left; // 左操作数
	double right; // 右操作数
	// 函数指针，指向 void (double, double)的函数指针
	// void (double, double) *operator 来帮助理解
	void (*operator)(double, double); 
} Operation;

double operationApply(Operation *operation);

double Plus(double left, double right);

double Minus(double left, double right);

double Multiply(double left, double right);

double Divide(double left, double right);

#endif __OPERTION_H__