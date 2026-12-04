/*

 [개념 정리 - 전처리기와 단순 매크로] (시험 단골)
 - 전처리기(preprocessor) : 컴파일하기에 앞서서 소스 파일을 처리하는 컴파일러의 한 부분
     # 으로 시작하는 지시자들을 처리 (#include, #define, #ifdef ...)
 - 단순 매크로 : #define 매크로 텍스트
     전처리기가 소스 파일에서 매크로를 텍스트로 "그대로 바꿔치기" (기계적인 텍스트 치환)
     #define MAX_SIZE 100   -> 소스의 MAX_SIZE 가 전부 100 으로 바뀐 뒤 컴파일
 - 여기서는 && 를 and 로, || 를 or 로 바꿔서 사용
     credits >= 120 and gpa >= 2.0   ->   credits >= 120 && gpa >= 2.0
 - 졸업 조건 : 120학점 이상 그리고 평균 2.0 이상

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define and &&	// and 를 && 로 치환
#define or ||

int main(void)
{
	int credits;
	double gpa;

	printf("Enter credits earned so far: ");
	scanf("%d", &credits);
	printf("Enter your GPA so far: ");
	scanf("%lf", &gpa);

	if (credits >= 120 and gpa >= 2.0)	// 전처리 후 : credits >= 120 && gpa >= 2.0
		printf("You can graduate. \n");
	else
		printf("You need to attend more. \n");

	return 0;
}
