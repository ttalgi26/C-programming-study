/*

 [개념 정리 - 정적 vs 동적 메모리 할당, malloc(), free()] (시험 단골)
 - 정적 메모리 할당 : 프로그램이 시작되기 전에 미리 정해진 크기의 메모리를 할당
     int sarray[10];   -> 크기가 실행 전에 결정됨
     더 큰 입력이 들어오면 처리 못 함 / 더 작은 입력이면 남은 공간 낭비
 - 동적 메모리 할당 : 실행 도중에 필요한 만큼 할당받음
     사용이 끝나면 시스템에 반납 -> 메모리를 매우 효율적으로 사용
     malloc() 계열 라이브러리 함수 사용 (<stdlib.h>)
 - 동적 메모리 할당 절차 : 할당 요청(malloc) -> 사용 -> 반납(free)
 - void *malloc(size_t size);  size 바이트 할당, 시작 주소 반환 (실패하면 NULL)
     void * 를 반환하므로 (char *) 처럼 형변환해서 사용
 - void free(void *ptr);  ptr 이 가리키는 동적 메모리 블록을 반납
 - 여기서는 char 1개(1바이트) 를 할당 : malloc(1 * sizeof(char))

*/

#include <stdio.h>
#include <stdlib.h>	// malloc, free, exit

int main(void)
{
	char* pc;

	pc = (char*)malloc(1 * sizeof(char));	// char 1개 할당
	if (pc == NULL) {	// 할당 실패 검사
		printf("Memory allocation error\n");
		exit(1);
	}

	*pc = 'a';	// 할당받은 공간에 저장
	printf("%c \n", *pc);

	free(pc);	// 반납

	return 0;
}
