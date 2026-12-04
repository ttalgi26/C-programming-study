/*

 [개념 정리 - #if, #elif, #else, #endif]
 - #if 조건 : 조건이 참이면 컴파일
     조건은 "상수" 여야 하고, 논리/관계 연산자 사용 가능
     #if (DEBUG == 1)    // DEBUG 값이 1 이면 컴파일
     #if (VERSION > 3)   // 버전이 3 이상이면 컴파일
 - #if 0 ~ #endif : 코드 덩어리를 통째로 주석 처리할 때 사용
     (안에 / * * / 주석이 있으면 / * * / 로는 감싸기 어려움)
 - 전처리기 지시어 정리
     #define 매크로 정의 / #include 파일 포함 / #undef 매크로 정의 해제
     #if #else #endif 조건에 따른 컴파일
     #ifdef #endif 매크로가 정의되어 있는 경우 컴파일
     #ifndef #endif 매크로가 정의되어 있지 않은 경우 컴파일
     #line 행번호 출력
 - 교재에는 조각 코드만 있어서 실행할 수 있게 만든 코드

*/

#include <stdio.h>

#define NATION 1	// 1 : 영어, 2 : 중국어, 그 외 : 기본

int main(void)
{
#if NATION == 1
	printf("Hello?\n");
#elif NATION == 2
	printf("Ni hao?\n");
#else
	printf("Hello World!\n");
#endif

#if 0	// 여기서부터 시작하여
	printf("This line is not compiled.\n");
	/* 여기에 주석이 있어도 문제 없음 */
#endif	// 여기까지 주석 처리된다.

	return 0;
}
