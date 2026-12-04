/*

 [개념 정리 - fseek() 로 파일 중간 내용 바꾸기]
 - "This is an house." 를 쓴 뒤, 처음에서 11바이트 위치로 이동해서 "apple" 을 덮어씀
     T h i s _ i s _ a n _ h o u s e .
     0 1 2 3 4 5 6 7 8 9 10 11 ...       <- 11번 위치 = 'h'
   결과 : "This is an apple."  (house 5글자를 apple 5글자로 덮어씀)
 - 교재 코드에 <stdlib.h> 가 빠져 있어서 추가 (exit 사용)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	FILE* fp;

	fp = fopen("data.txt", "w");
	if (fp == NULL) {
		printf("Cannot open file data.txt.");
		exit(1);
	}

	fputs("This is an house.", fp);
	fseek(fp, 11, SEEK_SET);	// 처음에서 11바이트 위치로
	fputs("apple", fp);	// 덮어쓰기 -> This is an apple.

	fclose(fp);

	return 0;
}
