/*

 [개념 정리 - 문자 단위 입력 fgetc()와 EOF] (시험 단골)
 - int fgetc(FILE *fp);  파일에서 문자 하나를 읽어서 반환
 - 파일의 끝에 도달하면 EOF (End Of File, 보통 -1) 를 반환
 - c 를 int 로 선언하는 이유 : EOF(-1) 를 일반 문자와 구별해서 받아야 하기 때문
 - while ((c = fgetc(fp)) != EOF)  -> 읽고, 대입하고, EOF 인지 비교 (괄호 주의!)
 - 먼저 lec13-fputc.c 를 실행해서 alphabet.txt 를 만들어야 함
 - 교재 코드에 <stdlib.h> 가 빠져 있어서 추가 (exit 사용)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	FILE* fp = NULL;
	int c;	// 정수 변수에 주의한다.

	fp = fopen("alphabet.txt", "r");
	if (fp == NULL) {
		fprintf(stderr, "Cannot open source file alphabet.txt.\n");
		exit(1);
	}

	while ((c = fgetc(fp)) != EOF)	// 파일 끝까지 한 글자씩
		putchar(c);

	fclose(fp);

	return 0;
}
