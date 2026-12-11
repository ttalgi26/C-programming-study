/*

 [개념 정리 - 동적 구조체 배열 + 파일 저장] (lec14-dyn_struct.c 에 파일 저장 추가)
 - 영화 개수 n 을 입력받아 struct movie 를 n 개 동적 생성 (13장 동적 메모리)
 - 입력한 영화 목록을 화면에 출력하고, movies.txt 에도 저장 (12장 파일 입출력)
 - 파일 저장 순서 : fopen -> fprintf 로 쓰기 -> fclose
     "a" (추가) 모드 : 실행할 때마다 movies.txt 끝에 이어서 저장 (없으면 새로 만듦)
     "w" 로 바꾸면 실행할 때마다 기존 내용을 지우고 새로 저장
     fopen 이 실패하면 NULL -> 반드시 검사 (안 하면 fprintf 에서 프로그램이 죽음)
 - fprintf 는 printf 와 사용법이 같고, 첫 번째 인수로 파일 포인터를 넘김
 - movies.txt 위치 : VS 에서 실행하면 프로젝트 폴더 (.c 파일이 있는 폴더)
 - getchar(); : scanf 가 남긴 줄바꿈 문자 제거 (그래야 다음 gets_s 가 제목을 제대로 읽음)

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
	FILE* fp;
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
		gets_s(ptr[i].title, 100);	// 중간에 공백이 있는 제목도 받을 수 있어야 한다.
		printf("Movie rating: ");
		scanf("%lf", &ptr[i].rating);
		getchar();	// 줄바꿈 문자 제거
	}

	printf("\n=======================\n");
	for (i = 0; i < n; i++) {
		printf("Movie title: %s \n", ptr[i].title);
		printf("Movie rating: %.1lf \n", ptr[i].rating);
	}
	printf("=======================\n");

	// 파일에 저장
	fp = fopen("movies.txt", "a");	// 추가 모드
	if (fp == NULL) {	// 열기 실패 검사
		printf("Cannot open file movies.txt.\n");
		free(ptr);
		exit(1);
	}
	for (i = 0; i < n; i++) {
		fprintf(fp, "Movie title: %s \n", ptr[i].title);	// 화면 대신 파일로
		fprintf(fp, "Movie rating: %.1lf \n", ptr[i].rating);
	}
	fclose(fp);
	printf("Saved to movies.txt\n");

	free(ptr);

	return 0;
}
