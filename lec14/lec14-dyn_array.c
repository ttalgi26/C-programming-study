/*

 [개념 정리 - 사용자가 입력하는 크기의 배열] (동적 할당을 쓰는 이유)
 - 정적 배열 int a[n]; 은 크기에 변수를 쓸 수 없음 (크기는 상수)
 - 동적 할당은 실행 중에 입력받은 items 만큼 만들 수 있음
     p = (int *)malloc(sizeof(int) * items);
 - 할당받은 뒤에는 p[i] 처럼 일반 배열과 똑같이 사용
 - 교재 코드 수정 : <stdlib.h>(malloc, free) 와 _CRT_SECURE_NO_WARNINGS(scanf) 가 빠져 있어서 추가,
   할당 실패 검사 추가

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int* p;
	int i, items;

	printf("How many items? ");
	scanf("%d", &items);

	p = (int*)malloc(sizeof(int) * items);	// 입력받은 크기만큼 할당
	if (p == NULL) {	// (추가)
		printf("Memory allocation error\n");
		exit(1);
	}

	for (i = 0; i < items; i++) {
		printf("Enter an item (integer): ");
		scanf("%d", &p[i]);	// 배열처럼 사용
	}

	printf("\nThe entered values are as follows: \n");
	for (i = 0; i < items; i++)
		printf("%d ", p[i]);
	printf("\n");

	free(p);

	return 0;
}
