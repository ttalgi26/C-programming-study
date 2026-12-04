/*

 [개념 정리 - 헤더 파일 중복 포함]
 - 실수로 "student.h" 를 2번 포함시켰지만 student.h 의 #ifndef 덕분에 오류가 나지 않음
 - VS : 한 프로젝트에 main.c, student.h 를 추가

*/

#include <stdio.h>
#include "student.h"
#include "student.h"	// 실수로 2번 포함시켰다!

int main(void)
{
	struct STUDENT s = { 1, "Kim" };

	printf("%d %s\n", s.number, s.name);

	return 0;
}
