/*

 [과제 5. 다중 소스를 이용하여 원의 면적 구하기]
 - 파일 구성 : main.c (main 함수) + cirarea.c (면적 함수, PI 매크로) + cirarea.h (함수 원형)
 - VS : 한 프로젝트에 3개 파일을 모두 추가 (cirarea.c 를 빼먹으면 링크 에러)
 - 빌드 : main.c, cirarea.c 를 각각 컴파일 -> main.obj, cirarea.obj -> 링크 -> 실행 파일
 - 실행 결과 (r 에 10 입력)
     r= 10
     Circle Area is 314.15
 - %.2f : 소수점 2자리까지 출력

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "cirarea.h"	// circle_area() 원형

int main(void)
{
	double r;

	printf("r= ");
	scanf("%lf", &r);	// 10 입력

	printf("Circle Area is %.2f\n", circle_area(r));	// cirarea.c 의 함수

	return 0;
}
