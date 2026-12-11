/*

 [과제 5. 다중 소스 - 원의 면적 계산 함수]
 - PI 는 이 파일에 매크로로 정의 (과제 조건)
 - PI 를 3.1415 로 해야 r = 10 일 때 결과가 과제 예시와 같은 314.15
   (3.141592 로 하면 314.1592 -> 소수점 2자리 출력 시 314.16 이 됨)

*/

#include "cirarea.h"

#define PI 3.1415	// 원주율 매크로

double circle_area(double r)
{
	return PI * r * r;
}
