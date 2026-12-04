/*

 [개념 정리 - 임의 접근, fseek(), ftell()] (시험 단골)
 - 순차 접근(sequential access) : 파일의 처음부터 순서대로 읽거나 씀
 - 임의 접근(random access) : 파일의 어느 위치에서든지 읽기와 쓰기 가능
 - 파일 포인터(위치 표시자) : 읽기/쓰기가 현재 어느 위치에서 이루어지는지 나타냄
 - int fseek(FILE *fp, long offset, int origin);   origin 에서 offset 바이트 이동
     SEEK_SET (0) 파일의 시작
     SEEK_CUR (1) 현재 위치
     SEEK_END (2) 파일의 끝
     fseek(fp, 0L, SEEK_SET);     // 파일의 처음으로
     fseek(fp, 0L, SEEK_END);     // 파일의 끝으로
     fseek(fp, 100L, SEEK_SET);   // 처음에서 100바이트
     fseek(fp, 50L, SEEK_CUR);    // 현재 위치에서 50바이트
     fseek(fp, -20L, SEEK_END);   // 끝에서 20바이트 앞으로
 - long ftell(FILE *fp); : 현재 위치(처음부터 몇 바이트인지)
     -> 끝으로 이동한 뒤 ftell 하면 = 파일 크기
 - 교재는 d:\lena(256x256).raw (65536 바이트) 를 쓰지만, 바로 실행해볼 수 있게
   lec13-fputc.c 가 만드는 alphabet.txt (26 바이트) 로 바꿈. long 출력은 %ld

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	long length;
	FILE* fp = fopen("alphabet.txt", "rb");	// 교재 : "d:\\lena(256x256).raw"

	if (fp == NULL) {
		printf("Cannot open file alphabet.txt.");
		exit(1);
	}

	fseek(fp, 0, SEEK_END);	// 파일의 끝으로 이동
	length = ftell(fp);	// 현재 위치 = 파일 크기
	printf("File size=%ld bytes\n", length);

	fclose(fp);

	return 0;
}
