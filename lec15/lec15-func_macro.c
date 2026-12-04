/*

 [개념 정리 - 매크로를 최대한 사용해서 원의 면적 계산]
 - PI : 단순 매크로
 - CIRCLE_AREA(r) : 함수 매크로
 - DEBUG 가 정의되어 있으면 "Debugging mode." 출력 (#ifdef)
 - 주의 : 교재의 CIRCLE_AREA(r) (PI*r*r) 는 r 에 괄호가 없음
     CIRCLE_AREA(radius)  -> 문제 없음
     CIRCLE_AREA(2 + 3)   -> (3.1415*2 + 3*2 + 3) = 15.28 (78.54 가 아님!)
     -> 안전하게 쓰려면 #define CIRCLE_AREA(r) (PI*(r)*(r))

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define DEBUG
#define PI 3.1415
#define CIRCLE_AREA(r) (PI*r*r)

int main(void)
{
	double radius, area;

#ifdef DEBUG
	printf("Debugging mode.\n");
#endif

	printf("Radius of the circle: ");
	scanf("%lf", &radius);

	area = CIRCLE_AREA(radius);	// (PI*radius*radius)
	printf("Area of the circle=%.2f", area);

	return 0;
}
