/*

 [개념 정리 - 성적을 파일에 기록하기 (fprintf)]
 - 사용자가 입력한 학번, 이름, 성적을 fprintf 로 scores.txt 에 한 줄씩 기록
 - 계속할지 y/n 을 _getche() 로 입력받음 (에코우 : 누른 글자가 화면에 보임, 엔터 없이 바로)
     _getch()  : 화면에 안 보임
     _getche() : 화면에 보임 (e = echo)
 - 교재 코드 수정 (VS 에서 그대로 돌리면 문제가 되는 부분)
     1) score 가 int 인데 scanf("%f") 로 입력 -> 값이 깨짐 -> double + "%lf" 로
     2) fprintf 에 줄바꿈이 없어서 모든 학생이 한 줄에 붙음 -> "\n" 추가
     3) getche() 는 VS 에서 deprecated 에러(C4996) -> _getche() + <conio.h>
     4) 실행 예시처럼 대문자 'N' 을 입력해도 끝나도록 'N' 도 검사
     5) exit() 사용 -> <stdlib.h> 추가

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>	// _getche()

int main(void)
{
	FILE* fp;
	int number;
	char name[30];
	double score;
	char ch;

	// 성적 파일을 쓰기 모드로 연다.
	fp = fopen("scores.txt", "w");
	if (fp == NULL) {
		printf("Cannot open score file scores.txt.\n");
		exit(0);
	}

	do {
		printf("\nStudent ID : ");
		scanf("%d", &number);
		printf("Name : ");
		scanf("%s", name);
		printf("Score : ");
		scanf("%lf", &score);

		fprintf(fp, "%d %s %.1f\n", number, name, score);	// 파일에 기록한다.

		printf("Continue adding data? (y/n) : ");
		ch = _getche();	// 에코우를 하면서 하나의 문자를 입력받는 함수
	} while (ch != 'n' && ch != 'N');

	fclose(fp);

	return 0;
}
