/*

 [과제 4. 열거형을 이용한 요일의 표현] (VS 프로젝트 이름 : enum2)
 - 교재 enum1.c 는 MON 부터 시작해서 day 0 이 monday
   -> day 0 이 sunday 가 되도록 수정
 - 방법 : 열거형의 맨 앞에 SUN 을 둠
     열거형은 값을 지정하지 않으면 첫 번째가 0, 그 다음부터 1씩 증가
     enum days { SUN, MON, TUE, WED, THU, FRI, SAT };   -> SUN=0, MON=1, ..., SAT=6
 - 같이 바꿔야 하는 것
     1) days_name[] 배열도 "sunday" 부터 (열거형 값 = 배열 인덱스라서 순서가 같아야 함)
     2) for 반복 범위도 SUN ~ SAT
 - 다른 방법 : enum days { MON = 1, TUE, WED, THU, FRI, SAT, SUN = 0 }; 처럼 값을 직접 지정해도 됨

*/

#include <stdio.h>

enum days { SUN, MON, TUE, WED, THU, FRI, SAT };	// SUN = 0 ~ SAT = 6

// 포인터들의 배열을 만들고 문자열 상수로 초기화한다. (sunday 부터)
char* days_name[] = {
	"sunday", "monday", "tuesday", "wednesday",
	"thursday", "friday", "saturday" };

int main(void)
{
	enum days d;

	for (d = SUN; d <= SAT; d++)	// 0 ~ 6
		printf("The name of day %d is %s\n", d, days_name[d]);

	return 0;
}
