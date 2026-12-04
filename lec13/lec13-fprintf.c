/*

 [개념 정리 - 형식화된 입출력 fprintf(), fscanf()] (시험 단골)
 - int fprintf(FILE *fp, const char *format, ...);
 - int fscanf(FILE *fp, const char *format, ...);
 - printf / scanf 와 사용법은 거의 같고, 대상이 화면/키보드가 아니라 파일
     키보드 --scanf--> 프로그램 --printf--> 화면
     파일   --fscanf-> 프로그램 --fprintf-> 파일
   앞에 붙은 f 는 file 을 뜻함
 - "a" (추가) 모드라서 실행할 때마다 sales.txt 끝에 한 줄씩 추가됨
 - 교재 제목 ex1.c

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	FILE* fp;

	fp = fopen("sales.txt", "a");	// 추가 모드
	fprintf(fp, "2022.3.1 Sales: %d \n", 200000);	// 파일에 형식화된 출력
	fclose(fp);

	return 0;
}
