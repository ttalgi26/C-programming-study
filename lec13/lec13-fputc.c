/*

 [개념 정리 - 문자 단위 출력 fputc()]
 - int fputc(int c, FILE *fp);  문자 c 를 파일 fp 에 씀
 - 'a' 부터 'z' 까지 26 글자를 alphabet.txt 에 씀 -> lec13-fgetc.c 에서 읽음
 - 오류 메시지는 fprintf(stderr, ...) 로 출력
     표준 스트림 (자동으로 생성됨)
       stdin  : 표준 입력 스트림 - 키보드
       stdout : 표준 출력 스트림 - 모니터 화면
       stderr : 표준 오류 스트림 - 모니터 화면
 - exit(1) : 프로그램을 즉시 종료 (<stdlib.h>)
 - 교재 제목은 fputs.c 지만 실제로는 fputc() 예제라서 파일 이름을 fputc 로 함
 - 교재 코드에 <stdlib.h> 가 빠져 있어서 추가 (exit 사용)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>	// exit()

int main(void)
{
	FILE* fp = NULL;

	fp = fopen("alphabet.txt", "w");	// 파일을 쓰기 모드로 연다.
	if (fp == NULL) {
		fprintf(stderr, "Cannot open file alphabet.txt.\n");
		exit(1);	// 프로그램을 종료한다.
	}

	char c;
	for (c = 'a'; c <= 'z'; c++)	// 'a'부터 'z'까지 파일에 쓴다.
		fputc(c, fp);

	fclose(fp);

	return 0;
}
