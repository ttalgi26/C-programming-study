/*

 [개념 정리 - 파일 열기와 닫기] (시험 단골)
 - 파일 처리 순서 : 파일 열기 -> 읽기/쓰기 -> 파일 닫기 (반드시 지킴)
 - FILE *fopen(const char *name, const char *mode);
     name 파일을 mode 로 열고, FILE 포인터를 반환 (실패하면 NULL)
 - int fclose(FILE *stream);   stream 이 가리키는 파일을 닫음
 - 파일 모드
     "r" 읽기 (파일이 없으면 실패 -> NULL)
     "w" 쓰기 (없으면 생성, 있으면 기존 내용 지워짐)
     "a" 추가 (있으면 끝에 추가, 없으면 생성)
 - 교재 코드 수정 : 열기에 실패(NULL)했는데도 fclose(fp) 를 호출하면 프로그램이 죽음
   -> 성공했을 때만 fclose 하도록 else 안으로 이동

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void)
{
	FILE* fp = NULL;	// 파일 포인터

	fp = fopen("sample.txt", "w");
	if (fp == NULL)
		printf("File open failed\n");
	else {
		printf("File open succeeded\n");
		fclose(fp);	// 열린 파일만 닫기
	}

	return 0;
}
