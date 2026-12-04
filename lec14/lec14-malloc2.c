/*

 [개념 정리 - 정수 배열을 동적으로 할당]
 - int 5개 : (int *)malloc(5 * sizeof(int))   <- malloc 은 "바이트" 단위라서 sizeof 를 곱함
 - 동적 메모리는 이름이 없고 주소(포인터)로만 접근
     *(pi + 1) = 2;   ==   pi[1] = 2;   (9장 포인터 : 포인터를 배열처럼 사용)
 - 교재는 값을 넣기만 하고 출력이 없어서 결과 확인용 출력 추가

*/

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int* pi;
	int i;

	pi = (int*)malloc(5 * sizeof(int));	// int 5개 = 20바이트
	if (pi == NULL) {
		printf("Memory allocation error\n");
		exit(1);
	}

	*pi = 1;	// pi[0] = 1;
	*(pi + 1) = 2;	// pi[1] = 2;
	*(pi + 2) = 3;	// pi[2] = 3;
	*(pi + 3) = 4;	// pi[3] = 4;
	*(pi + 4) = 5;	// pi[4] = 5;

	for (i = 0; i < 5; i++)	// (추가) 출력
		printf("%d\n", pi[i]);

	free(pi);

	return 0;
}
