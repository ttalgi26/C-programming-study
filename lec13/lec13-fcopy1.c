/*

 [개념 정리 - 텍스트 파일 복사 (fgetc + fputc)]
 - 원본 파일(fp1)은 "r", 복사 파일(fp2)은 "w" 로 열기
 - 파일 포인터 2개를 동시에 사용
 - fopen 과 NULL 검사를 한 줄에 : if ((fp1 = fopen(file1, "r")) == NULL)
     대입 결과를 괄호로 묶고 비교 (괄호 없으면 == 가 먼저 계산됨)
 - 한 글자씩 읽어서 그대로 쓰기 : while ((c = fgetc(fp1)) != EOF) fputc(c, fp2);
 - 다 쓰면 두 파일 모두 fclose

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	FILE* fp1, * fp2;
	char file1[100], file2[100];

	printf("Source file name: ");
	scanf("%s", file1);
	printf("Destination file name: ");
	scanf("%s", file2);

	// 첫번째 파일을 읽기 모드로 연다.
	if ((fp1 = fopen(file1, "r")) == NULL)
	{
		fprintf(stderr, "Cannot open source file %s.\n", file1);
		exit(1);
	}

	// 두번째 파일을 쓰기 모드로 연다.
	if ((fp2 = fopen(file2, "w")) == NULL)
	{
		fprintf(stderr, "Cannot open destination file %s.\n", file2);
		exit(1);
	}

	int c;
	// fp1에서 한 글자씩 읽어서 fp2로 쓴다.
	while ((c = fgetc(fp1)) != EOF)
		fputc(c, fp2);

	fclose(fp1);
	fclose(fp2);

	return 0;
}
