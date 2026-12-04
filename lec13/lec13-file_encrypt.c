/*

 [개념 정리 - 파일 암호화 (XOR)] (12장 Mini Project)
 - 교재에는 설명만 있어서 직접 작성함
 - 파일 안의 모든 문자(바이트)에 암호키와 비트 XOR(^) 연산을 적용
 - 같은 키로 한 번 더 XOR 하면 원래대로 복호화 : (a ^ k) ^ k = a
     -> 암호화한 파일을 이 프로그램에 다시 넣으면 원본이 나옴
 - XOR 결과는 텍스트가 아닐 수 있어서 이진 모드("rb", "wb") 로 읽고 씀
 - fgetc / fputc 로 한 바이트씩 처리 (lec13-fcopy1 과 같은 구조 + XOR 만 추가)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define KEY 0x5A	// 암호키

int main(void)
{
	FILE* fp1, * fp2;
	char file1[100], file2[100];
	int c;

	printf("Source file name: ");
	scanf("%s", file1);
	printf("Destination file name: ");
	scanf("%s", file2);

	if ((fp1 = fopen(file1, "rb")) == NULL) {
		fprintf(stderr, "Cannot open source file %s.\n", file1);
		exit(1);
	}
	if ((fp2 = fopen(file2, "wb")) == NULL) {
		fprintf(stderr, "Cannot open destination file %s.\n", file2);
		exit(1);
	}

	while ((c = fgetc(fp1)) != EOF)
		fputc(c ^ KEY, fp2);	// XOR 해서 쓰기

	fclose(fp1);
	fclose(fp2);
	printf("Done. Run again with the output file to decrypt.\n");

	return 0;
}
