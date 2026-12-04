/*

 [개념 정리 - 함수 매크로와 주의할 점] (시험 단골)
 - 함수 매크로 : 함수처럼 인수를 받는 매크로
     #define SUM(x, y)          ((x) + (y))
     #define AVERAGE(x, y, z)   (((x) + (y) + (z)) / 3)
     #define SQUARE(x)          ((x) * (x))
 - 자료형이 없어서 정수, 실수 모두 사용 가능 : SQUARE(7), SQUARE(1.23)
 - 주의 1) 매개변수는 반드시 괄호로 감싸야 함 (단순 치환이라서)
     #define SQUARE(x) x*x
     v = SQUARE(a+b);   ->   v = a+b*a+b;   (의도와 다름!)
 - 주의 2) 증감 연산자를 인수로 넣으면 안 됨 (논리 오류)
     SQUARE(++x)  ->  ((++x) * (++x))   x 가 두 번 증가, 결과는 컴파일러마다 다를 수 있음
 - 함수 매크로의 장단점
     장점 : 함수 호출 단계가 필요 없어 실행 속도가 빠르다
     단점 : 사용한 곳마다 펼쳐져서 소스 코드의 길이가 길어진다
     -> 간단한 기능은 매크로를 사용

*/

#include <stdio.h>

#define SQUARE(x) ((x) * (x))

int main(void)
{
	int x = 2;

	printf("SQUARE(3) = %d\n", SQUARE(3));	// 상수에도 적용 가능
	printf("SQUARE(1.2) = %f\n", SQUARE(1.2));	// 실수에도 적용 가능
	printf("SQUARE(2+3) = %d\n", SQUARE(2 + 3));	// 수식에도 적용 가능 -> 괄호 덕분에 25
	printf("x = %d\n", x);	// 변수에도 적용 가능
	printf("SQUARE(x) = %d\n", SQUARE(x));	// 변수에도 적용 가능
	printf("SQUARE(++x) = %d\n", SQUARE(++x));	// 논리 오류 : ((++x) * (++x))

	return 0;
}
