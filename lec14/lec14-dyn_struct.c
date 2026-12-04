/*

 [개념 정리 - 동적 구조체 배열 (영화 DVD 정리)]
 - 영화 개수 n 을 입력받아서 struct movie 를 n 개 동적 생성
     ptr = (struct movie *)malloc(n * sizeof(struct movie));
 - 제목에 공백이 있을 수 있어서 gets_s 사용
 - getchar(); 로 줄바꿈 문자 제거 (중요!)
     scanf("%d") / scanf("%lf") 는 숫자만 읽고 엔터('\n')를 입력 버퍼에 남김
     -> 그 다음 gets_s 가 남은 '\n' 을 빈 줄로 읽어버림 -> getchar() 로 미리 버림

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// 영화를 구조체로 표현
struct movie
{
	char title[100];	// 영화 제목
	double rating;	// 영화 평점
};

int main(void)
{
	struct movie* ptr;
	int i, n;

	printf("Number of movies: ");
	scanf("%d", &n);
	getchar();	// 줄바꿈 문자 제거

	ptr = (struct movie*)malloc(n * sizeof(struct movie));
	if (ptr == NULL) {
		printf("Memory allocation error\n");
		exit(1);
	}

	for (i = 0; i < n; i++) {
		printf("Movie title: ");
		gets_s(ptr[i].title, 100);	// 중간에 공백이 있는 제목도 받을 수도 있어야 한다.
		printf("Movie rating: ");
		scanf("%lf", &ptr[i].rating);
		getchar();	// 줄바꿈 문자 제거
	}

	printf("\n=======================\n");
	for (i = 0; i < n; i++) {
		printf("Movie title: %s \n", ptr[i].title);
		printf("Movie rating: %lf \n", ptr[i].rating);
	}
	printf("=======================\n");

	free(ptr);

	return 0;
}
