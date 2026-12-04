/*

 [개념 정리 - 다중 소스 파일 : 함수를 따로 모아둔 파일]
 - power() 함수의 정의(몸체)만 이 파일에 있음
 - main() 은 main.c 에 있음 (main 은 프로그램 전체에 하나만!)

*/

#include "power.h"

double power(int x, int y)	// x 의 y 제곱
{
	double result = 1.0;
	int i;

	for (i = 0; i < y; i++)
		result *= x;

	return result;
}
