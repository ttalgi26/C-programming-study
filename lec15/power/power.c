/*

 [개념 정리 - 다중 소스 파일 : 함수만 모아둔 파일]
 - power() 함수의 정의(몸체)만 있음, main() 은 main.c 에
 - 교재 코드 수정 : 교재의 power.c 에는 "return 0; }" 가 한 번 더 들어가 있는 오타가 있어서
   (중괄호 짝이 안 맞아 컴파일 에러) 정리함

*/

// 다중 소스 파일
#include "power.h"

double power(int x, int y)
{
	double result = 1.0;
	int i;

	for (i = 0; i < y; i++)
		result *= x;

	return result;
}
