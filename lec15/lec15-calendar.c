/*

 [개념 정리 - 달력 프로그램 (전처리기로 언어 버전 만들기)] (14장 Mini Project)
 - 교재에는 설명만 있어서 직접 작성함
 - 화면에 현재 월의 달력을 출력
 - #define KOREAN 을 켜면 한국어 버전, 끄면 영어 버전 (#ifdef ~ #else ~ #endif)
     한국어 버전은 콘솔 인코딩에 따라 글자가 깨질 수 있음
 - 오늘 날짜 (<time.h>)
     time_t t;  time(&t);              // 현재 시각
     printf("%s", ctime(&t));          // Fri May 7 16:57:44 2021
     struct tm *now = localtime(&t);   // 연, 월, 일, 요일로 나눠진 구조체
       now->tm_year + 1900 : 연도,  now->tm_mon + 1 : 월 (0 부터 시작이라 +1)
       now->tm_mday : 일,  now->tm_wday : 요일 (0 = 일요일)
 - 이번 달 1일의 요일 = (오늘 요일 - (오늘 날짜 - 1) % 7 + 7) % 7
 - 이번 달 일수 : 2월은 윤년이면 29일 (5장 윤년 조건)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <time.h>

//#define KOREAN	// 주석을 풀면 한국어 버전

#ifdef KOREAN
#define TITLE "%d년 %d월\n"
#define WEEK " 일 월 화 수 목 금 토\n"
#else
#define TITLE "%d / %d\n"
#define WEEK " Su Mo Tu We Th Fr Sa\n"
#endif

int main(void)
{
	int days_in_month[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	time_t t;
	struct tm* now;
	int year, month, first, days, d;

	time(&t);
	printf("%s", ctime(&t));	// 오늘 날짜

	now = localtime(&t);
	year = now->tm_year + 1900;
	month = now->tm_mon + 1;
	first = (now->tm_wday - (now->tm_mday - 1) % 7 + 7) % 7;	// 1일의 요일

	days = days_in_month[month - 1];
	if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
		days = 29;	// 윤년

	printf(TITLE, year, month);
	printf(WEEK);
	for (d = 0; d < first; d++)	// 1일 앞 빈칸
		printf("   ");
	for (d = 1; d <= days; d++) {
		printf("%3d", d);
		if ((first + d) % 7 == 0)	// 토요일 다음 줄바꿈
			printf("\n");
	}
	printf("\n");

	return 0;
}
