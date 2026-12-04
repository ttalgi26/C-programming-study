/*

 [개념 정리 - extern 외부 변수 사용하는 쪽]
 - extern double gx, gy; : main.c 에 정의된 전역 변수 gx, gy 를 이 파일에서 사용
 - 교재 그림은 int power(void) 지만 결과가 double 이라 double 로 함

*/

extern double gx, gy;	// 외부 소스 파일(main.c)에 선언된 변수

double power(void)
{
	double result = 1.0;
	int i;

	for (i = 0; i < (int)gy; i++)
		result *= gx;	// main.c 의 gx 사용

	return result;
}
