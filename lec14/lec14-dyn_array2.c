/*

 [개념 정리 - 동적 배열을 난수로 채우고 최대값 찾기]
 - 크기 1000 인 int 배열을 동적 할당 -> rand() 로 채움
 - 최대값 알고리즘 (7장) : 첫 원소를 max 로 가정 -> 더 큰 값을 찾으면 갱신
 - srand() 가 없어서 실행할 때마다 같은 난수 -> 같은 최대값 (교재 실행 결과 32757)

*/

#include <stdio.h>
#include <stdlib.h>
#define SIZE 1000

int main(void)
{
	int* p = NULL;
	int i = 0;

	p = (int*)malloc(SIZE * sizeof(int));
	if (p == NULL) {
		printf("Memory allocation error\n");
		exit(1);
	}

	for (i = 0; i < SIZE; i++)
		p[i] = rand();	// 0 ~ RAND_MAX

	int max = p[0];	// 첫 원소를 최대값으로 가정
	for (i = 1; i < SIZE; i++) {
		if (p[i] > max)
			max = p[i];
	}
	printf("Maximum value=%d \n", max);

	free(p);

	return 0;
}
