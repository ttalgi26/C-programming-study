/*

 [개념 정리 - 텍스트 파일 vs 이진 파일, fwrite()] (시험 단골)
 - 텍스트 파일 : 모든 데이터가 아스키 코드로 변환되어 저장 (사람이 읽을 수 있음, 줄 단위)
     예) C 소스 파일, 메모장 파일
 - 이진 파일 : 컴퓨터에서 데이터를 표현하는 방식 그대로 저장 (사람은 못 읽음, 줄 구분 없음)
     예) 실행 파일, 사운드 파일, 이미지 파일
     ex) 정수 123456 -> 텍스트 : '1''2''3''4''5''6' 6바이트 / 이진 : int 4바이트 그대로
 - 이진 파일 모드 : "rb" 읽기, "wb" 쓰기, "ab" 추가 (b = binary)
 - size_t fwrite(const void *buffer, size_t size, size_t count, FILE *fp);
     buffer 에서 size 바이트짜리 항목을 count 개 씀, 쓴 항목 수를 반환
     int x = 123456;  fwrite(&x, sizeof(int), 1, fp);   // 정수 1개
 - 교재 코드에 fclose 와 <stdlib.h> 가 빠져 있어서 추가

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int buffer[] = { 10, 20, 30, 40, 50 };
	FILE* fp = NULL;
	size_t i, size, count;

	fp = fopen("binary.bin", "wb");	// 이진 쓰기 모드
	if (fp == NULL)
	{
		fprintf(stderr, "Cannot open file binary.bin.");
		exit(1);
	}

	size = sizeof(buffer[0]);	// 항목 하나의 크기 (int 4바이트)
	count = sizeof(buffer) / sizeof(buffer[0]);	// 항목 개수 (5)
	i = fwrite(&buffer, size, count, fp);	// 쓴 항목 수 반환
	printf("%d items written.\n", (int)i);

	fclose(fp);	// (추가)

	return 0;
}
