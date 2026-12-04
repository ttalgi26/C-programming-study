/*

 [개념 정리 - 전처리기와 매크로] (요약 슬라이드 범위)
 - 전처리기(preprocessor) : 컴파일하기에 앞서서 소스 파일을 처리하는 컴파일러의 한 부분
     # 기호로 시작하는 지시자를 처리 (#include 도 전처리기 지시어)
 - 전처리기 지시어
     #define               매크로 정의
     #include              파일 포함
     #undef                매크로 정의 해제
     #if, #else, #endif    조건에 따른 컴파일
     #ifdef, #endif        매크로가 정의되어 있는 경우 컴파일
     #ifndef, #endif       매크로가 정의되어 있지 않은 경우 컴파일
     #line                 행번호 출력
 - 단순 매크로 : #define 매크로 텍스트   -> 매크로를 "텍스트" 로 바꿈 (단순 치환)
     #define PI 3.141592
     #define MAX_SIZE 100
 - 함수 매크로 : 인수를 받는 매크로
     #define MIN(x, y) ((x) < (y) ? (x) : (y))
     #define ABS(x)    ((x) > 0 ? (x) : -(x))
   장점 : 함수 호출 단계가 필요 없어 실행 속도가 빠르다
   단점 : 사용할 때마다 코드가 펼쳐져서 소스 코드(실행 파일)의 길이가 길어진다
   -> 간단한 기능은 매크로를 사용
 - 괄호를 빼먹으면 안 되는 이유 (단순 치환이라서)
     #define SQUARE_BAD(x) x * x
     SQUARE_BAD(1 + 2)  ->  1 + 2 * 1 + 2  = 5   (9 가 아님!)
     #define SQUARE(x) ((x) * (x))
     SQUARE(1 + 2)      ->  ((1 + 2) * (1 + 2)) = 9

*/

#include <stdio.h>

#define PI 3.141592	// 단순 매크로
#define MAX_SIZE 100

#define MIN(x, y) ((x) < (y) ? (x) : (y))	// 함수 매크로
#define ABS(x) ((x) > 0 ? (x) : -(x))
#define SQUARE_BAD(x) x * x	// 괄호 없음 -> 잘못된 결과
#define SQUARE(x) ((x) * (x))

#define DEBUG	// 정의만 해도 #ifdef 로 검사 가능

int main(void)
{
	printf("PI = %f, MAX_SIZE = %d\n", PI, MAX_SIZE);
	printf("MIN(3, 7) = %d\n", MIN(3, 7));	// 3
	printf("ABS(-5) = %d\n", ABS(-5));	// 5
	printf("SQUARE_BAD(1 + 2) = %d\n", SQUARE_BAD(1 + 2));	// 5 (1 + 2 * 1 + 2)
	printf("SQUARE(1 + 2) = %d\n", SQUARE(1 + 2));	// 9

#ifdef DEBUG	// DEBUG 가 정의되어 있으면 컴파일
	printf("DEBUG is defined.\n");
#else
	printf("DEBUG is not defined.\n");
#endif

	return 0;
}
