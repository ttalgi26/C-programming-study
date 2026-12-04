/*

 [개념 정리 - 다중 소스 파일] (요약 슬라이드 범위)
 - 단일 소스 파일의 단점
     파일의 크기가 너무 커진다
     소스 파일을 다시 사용하기가 어려움
 - 다중 소스 파일의 장점
     서로 관련된 코드만을 모아서 하나의 소스 파일로 할 수 있음
     소스 파일을 재사용하기가 간편함
 - 빌드 과정
     power.c --컴파일--> power.obj --+
                                     +--링크--> main.exe
     main.c  --컴파일--> main.obj  --+
     소스 파일(.c) -> 오브젝트 파일(.obj) -> 실행 파일(.exe)
 - 비주얼 스튜디오 : 한 프로젝트에 main.c, power.c, power.h 를 모두 추가해야 함
   (power.c 를 빼먹으면 "확인할 수 없는 외부 기호" 링크 에러)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "power.h"	// 내가 만든 헤더 -> power() 원형

int main(void)
{
	int x, y;

	printf("Enter x and y: ");
	scanf("%d %d", &x, &y);
	printf("%d ^ %d = %f\n", x, y, power(x, y));	// power.c 에 있는 함수

	return 0;
}
