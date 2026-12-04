/*

 [개념 정리 - 동적 메모리 할당] (요약 슬라이드 범위)
 - 프로그램이 메모리를 할당받는 방법 2가지
     정적(static)  : 프로그램 작성 시 크기가 정해짐 (int a[100];) -> 실행 중 크기 변경 불가
     동적(dynamic) : 실행 도중에 필요한 만큼 할당받음
 - 동적 메모리 할당
     실행 도중에 동적으로 메모리를 할당받는 것
     사용이 끝나면 시스템에 메모리를 반납 (free)
     필요한 만큼만 할당받아 메모리를 매우 효율적으로 사용
     malloc() 계열의 라이브러리 함수 사용 (<stdlib.h>)
 - void *malloc(size_t size);   // size_t 는 부호 없는 정수 타입
     size 바이트만큼의 동적 메모리를 할당, 시작 주소를 반환 (실패하면 NULL)
     void * 를 반환하므로 원하는 포인터형으로 형변환 : p = (char *)malloc(100);
 - void free(void *ptr);
     ptr 이 가리키는 동적 메모리 블록을 반납
     free 안 하면 메모리 누수(memory leak)
 - 정수 n 개 할당 : (int *)malloc(n * sizeof(int))   <- 바이트 단위라 sizeof 곱하기

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>	// malloc, free
#include <string.h>

int main(void)
{
	char* p;
	int* list;
	int n, i;

	// 슬라이드 예 : 100 바이트 할당
	p = (char*)malloc(100);
	if (p == NULL) {	// 할당 실패 검사
		printf("Memory allocation error.\n");
		return 1;
	}
	strcpy(p, "Dynamic memory");
	printf("%s\n", p);
	free(p);	// 반납

	// 실행 중에 크기를 정하는 배열
	printf("How many integers? ");
	scanf("%d", &n);
	list = (int*)malloc(n * sizeof(int));	// int n 개
	if (list == NULL) return 1;

	for (i = 0; i < n; i++)
		list[i] = (i + 1) * 10;	// 포인터를 배열처럼 사용
	for (i = 0; i < n; i++)
		printf("%d ", list[i]);
	printf("\n");

	free(list);	// 반납

	return 0;
}
