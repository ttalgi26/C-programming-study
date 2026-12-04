/*

 [개념 정리 - 이진 파일 읽기 fread()]
 - size_t fread(void *buffer, size_t size, size_t count, FILE *fp);
     fp 에서 size 바이트짜리 항목을 count 개 읽어서 buffer 에 저장, 실제로 읽은 항목 수를 반환
     int x;  fread(&x, sizeof(int), 1, fp);                 // 정수 1개
     int buffer[10];  fread(buffer, sizeof(int), 10, fp);   // 정수 10개
 - 먼저 lec13-binary1.c 를 실행해서 binary.bin 을 만들어야 함
 - 교재 코드는 10개를 출력하지만 binary.bin 에는 5개만 있어서 나머지 5개는 쓰레기 값
   -> fread 가 반환한 "실제로 읽은 개수" 만큼만 출력하도록 수정

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define SIZE 10

int main(void)
{
	int buffer[SIZE];
	FILE* fp = NULL;
	int i, n;

	fp = fopen("binary.bin", "rb");	// 이진 읽기 모드
	if (fp == NULL) {
		fprintf(stderr, "Cannot open file binary.bin.");
		return 1;
	}

	n = (int)fread(buffer, sizeof(int), SIZE, fp);	// 실제로 읽은 개수 (5)
	for (i = 0; i < n; i++)
		printf("%d ", buffer[i]);

	fclose(fp);

	return 0;
}
