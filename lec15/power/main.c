/*

 [개념 정리 - 다중 소스 파일] (시험 단골)
 - 단일 소스 파일의 단점 : 파일의 크기가 너무 커진다, 소스 파일을 다시 사용하기 어렵다
 - 다중 소스 파일의 장점 : 서로 관련된 코드만 모아서 하나의 소스 파일로, 재사용이 간편
 - 빌드 과정 : 각 소스 파일을 따로 컴파일 -> 오브젝트 파일들을 링크 -> 실행 파일
     power.c --컴파일--> power.obj --+
                                     +--링크--> main.exe
     main.c  --컴파일--> main.obj  --+
 - VS : 한 프로젝트에 main.c, power.c, power.h 를 모두 추가해야 함
 - 실행 예 : x = 9, y = 2 -> 9 to the power of 2 is 81.000000

*/

// 다중 소스 파일
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "power.h"	// power() 원형

int main(void)
{
	int x, y;

	printf("Enter x:");
	scanf("%d", &x);
	printf("Enter y:");
	scanf("%d", &y);
	printf("%d to the power of %d is %f\n", x, y, power(x, y));	// power.c 의 함수

	return 0;
}
