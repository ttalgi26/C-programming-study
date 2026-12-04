/*

 [개념 정리 - #ifdef 조건부 컴파일] (시험 단골)
 - #ifdef 매크로 ~ #else ~ #endif
     매크로가 정의되어 있으면 #ifdef 부분을, 아니면 #else 부분을 컴파일
     (컴파일에 포함되지 않은 부분은 아예 실행 파일에 없음)
 - 하나의 소스로 리눅스 버전과 윈도우즈 버전을 만드는 예
     #define LINUX 가 있으면 Linux 버전 (scanf)
     #define LINUX 를 주석 처리하면 Windows 버전 (scanf_s)
 - 디버깅에도 사용
     #define DEBUG
     #ifdef DEBUG
         printf("x=%d, y=%d\n", x, y);   // DEBUG 가 정의되면 컴파일에 포함
     #endif
     //#define DEBUG 처럼 주석 처리하면 포함되지 않음
 - VS 에서 LINUX 쪽 scanf 가 에러(C4996) 나지 않도록 _CRT_SECURE_NO_WARNINGS 추가

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define LINUX	// 이 줄을 주석 처리하면 Windows 버전

int main(void)
{
	int n;

#ifdef LINUX
	printf("Linux version. \n");
	printf("Enter an integer:");
	scanf("%d", &n);
#else
	printf("Windows version. \n");
	printf("Enter an integer:");
	scanf_s("%d", &n);
#endif

	return 0;
}
