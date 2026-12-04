/*

 [개념 정리 - 스트림과 파일 처리] (요약 슬라이드 범위)
 - 스트림(stream) : 입력과 출력을 바이트(byte)들의 흐름으로 생각하는 것
     키보드 -> 프로그램 (입력 스트림),  프로그램 -> 화면/프린터/파일 (출력 스트림)
 - 파일 처리 순서 (반드시 지켜야 함) : 파일 열기 -> 파일 읽기와 쓰기 -> 파일 닫기
 - 디스크 파일은 FILE 구조체를 이용하여 접근
   FILE 구조체를 가리키는 포인터 = 파일 포인터(file pointer)   FILE *fp;
 - 파일 열기 : FILE *fopen(const char *name, const char *mode);
     fp = fopen("test.txt", "w");   -> 실패하면 NULL 반환 (반드시 검사)
 - 파일 닫기 : int fclose(FILE *stream);   fclose(fp);
 - 파일 모드
     "r" : 읽기 모드로 파일을 연다 (파일의 처음부터 읽음)
     "w" : 쓰기 모드로 파일을 생성. 파일이 없으면 생성, 이미 있으면 기존 내용이 지워짐
     "a" : 추가 모드로 연다. 같은 이름의 파일이 있으면 끝에 추가, 없으면 새로 만듦
 - 읽기/쓰기 함수 (요약 슬라이드에는 없고 사용 예시용)
     fprintf(fp, ...) : printf 처럼 파일에 쓰기
     fgets(buf, 크기, fp) : 파일에서 한 줄 읽기 (끝이면 NULL)
 - 비주얼 스튜디오에서 fopen 은 _CRT_SECURE_NO_WARNINGS 필요 (scanf 와 같은 이유)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void)
{
	FILE* fp;	// 파일 포인터
	char line[100];

	// 1) "w" : 새로 쓰기 (있으면 내용 지워짐)
	fp = fopen("test.txt", "w");
	if (fp == NULL) {	// 열기 실패 검사
		printf("File open error.\n");
		return 1;
	}
	fprintf(fp, "Hello File!\n");
	fprintf(fp, "Line 2\n");
	fclose(fp);	// 닫기

	// 2) "a" : 끝에 추가
	fp = fopen("test.txt", "a");
	if (fp == NULL) return 1;
	fprintf(fp, "Appended line\n");
	fclose(fp);

	// 3) "r" : 처음부터 읽기
	fp = fopen("test.txt", "r");
	if (fp == NULL) return 1;
	while (fgets(line, sizeof(line), fp) != NULL)	// 한 줄씩 끝까지
		printf("%s", line);
	fclose(fp);

	return 0;
}
