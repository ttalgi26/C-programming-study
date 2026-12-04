/*

 [개념 정리 - 구조체를 동적으로 생성]
 - 구조체 2개 : (struct Book *)malloc(2 * sizeof(struct Book))
 - 접근 방법 (모두 같은 의미)
     p[0].number   ==  (*p).number      ==  p->number
     p[1].number   ==  (*(p + 1)).number  ==  (p + 1)->number
   (교재 주석의 (*p+1).number 는 오타 -> (*(p+1)).number 가 맞음)
 - 문자열 멤버는 strcpy 로 저장
 - 교재는 값을 넣기만 해서 결과 확인용 출력 추가

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
	int number;
	char title[100];
};

int main(void)
{
	struct Book* p;

	p = (struct Book*)malloc(2 * sizeof(struct Book));	// 구조체 2개
	if (p == NULL) {
		printf("Memory allocation error\n");
		exit(1);
	}

	p[0].number = 1;	// (*p).number = 1
	strcpy(p[0].title, "C Programming");
	p[1].number = 2;	// (*(p+1)).number = 2
	strcpy(p[1].title, "Data Structure");

	printf("%d %s\n", p->number, p->title);	// (추가) p[0]
	printf("%d %s\n", (p + 1)->number, (p + 1)->title);	// (추가) p[1]

	free(p);

	return 0;
}
