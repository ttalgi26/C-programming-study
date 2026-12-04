/*

 [개념 정리 - 한 줄씩 쓰고 읽기 fputs(), fgets()]
 - fputs(s, fp) : 문자열 s 를 fp 에 쓴다 (줄바꿈을 자동으로 붙이지 않음!)
 - fgets(s, 크기, fp) : fp 에서 한 줄을 읽어서 s 에 저장 (끝이면 NULL 반환)
 - 사용자가 아무것도 입력하지 않으면(빈 줄) strlen(str) == 0 -> 반복 종료
 - 교재 코드는 쓰기만 하고, fputs 가 줄바꿈을 안 붙여서 파일에 모든 줄이 한 줄로 붙어서 저장됨
   -> (추가) 각 줄 뒤에 "\n" 도 쓰고, 다시 열어서 fgets 로 읽어 출력하는 부분 추가
 - 교재 코드에 <string.h>(strlen), <stdlib.h>(exit) 가 빠져 있어서 추가

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
	FILE* fp;
	char str[100];

	fp = fopen("file.txt", "w");
	if (fp == NULL) {
		fprintf(stderr, "Cannot open file file.txt.\n");
		exit(0);
	}

	do {
		gets_s(str, sizeof(str));	// 사용자로부터 한 줄을 받는다.
		fputs(str, fp);	// 한 줄을 파일에 쓴다.
		fputs("\n", fp);	// (추가) 줄바꿈
	} while (strlen(str) != 0);	// 사용자가 아무것도 적지 않으면 반복 루프 탈출

	fclose(fp);

	// (추가) 다시 열어서 한 줄씩 읽기
	fp = fopen("file.txt", "r");
	if (fp == NULL) exit(0);
	printf("--- file.txt ---\n");
	while (fgets(str, sizeof(str), fp) != NULL)	// 끝이면 NULL
		printf("%s", str);
	fclose(fp);

	return 0;
}
