/*

 [개념 정리 - main() 함수의 인수 (명령줄 인수)] (시험 단골)
 - 외부로부터 입력을 받는 main() 함수 형태
     int main(int argc, char *argv[])
       argc : 인수의 개수 (argument count) - 프로그램 이름 포함
       argv : 인수 문자열들의 배열 (argument vector) - 포인터들의 배열
 - C:\cprogram> mainarg src dst   로 실행하면
     argc = 3
     argv[0] = "mainarg"   <- 프로그램 이름
     argv[1] = "src"
     argv[2] = "dst"
 - 중간점검 : "C>test a b c" 를 입력하면 argc = 4, argv[0] = "test", argv[1] = "a", argv[2] = "b", argv[3] = "c"
 - VS 에서 인수 주기 : 프로젝트 속성 -> 디버깅 -> 명령 인수 에 "src dst" 입력

*/

#include <stdio.h>

int main(int argc, char* argv[])
{
	int i = 0;

	for (i = 0; i < argc; i++)
		printf("command-line string %d = %s\n", i, argv[i]);

	return 0;
}
