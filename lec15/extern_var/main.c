/*

 [개념 정리 - 다중 소스 파일에서 외부 변수 extern] (시험 단골)
 - 다른(외부) 소스 파일에 선언된 전역 변수를 사용하려면 extern 을 사용
     main.c  : double gx, gy;          <- 전역 변수 "정의" (메모리 할당)
     power.c : extern double gx, gy;   <- "다른 파일에 있는 변수를 쓰겠다" 는 선언 (메모리 할당 X)
 - extern 을 빼고 power.c 에도 double gx, gy; 를 쓰면 같은 이름의 변수가 두 번 정의됨
 - VS : 한 프로젝트에 main.c, power.c 를 모두 추가
 - 교재 그림을 실행할 수 있게 만든 코드 (gx 를 gy 번 곱함)

*/

#include <stdio.h>

double gx, gy;	// 전역 변수 정의 (power.c 에서 extern 으로 사용)

double power(void);	// power.c 에 있는 함수의 원형

int main(void)
{
	gx = 10.0;	// power.c 에서도 이 값을 사용
	gy = 3.0;

	printf("%f to the power of %f is %f\n", gx, gy, power());	// 1000.000000

	return 0;
}
