/*

 [개념 정리 - 비트 조작 매크로]
 - 아두이노 같은 하드웨어는 입출력이 비트 단위 -> 비트 연산이 중요 (4장 비트 연산자)
     #define SETBIT(x, n)   ((x) |= (1<<(n)))    // n 번 비트를 1 로
     #define CLEARBIT(x, n) ((x) &= ~(1<<(n)))   // n 번 비트를 0 으로
     #define TESTBIT(x, n)  ((x) & (1<<(n)))     // n 번 비트 검사 (0 이 아니면 1)
 - 1<<n : n 번째 비트만 1 인 마스크
     1<<8 = 0x100
 - x = 0x1011
     SETBIT(x, 8)   -> 0x1011 | 0x100  = 0x1111
     CLEARBIT(x, 8) -> 0x1111 & ~0x100 = 0x1011
 - 교재 코드에 TESTBIT 사용 예가 없어서 추가

*/

#include <stdio.h>

#define SETBIT(x, n) ((x) |= (1<<(n)))
#define CLEARBIT(x, n) ((x) &= ~(1<<(n)))
#define TESTBIT(x, n) ((x) & (1<<(n)))

int main(void)
{
	int x = 0x1011;

	printf("Before SETBIT(x, 8), x = %x\n", x);
	SETBIT(x, 8);
	printf("After SETBIT(x, 8), x = %x\n", x);	// 1111
	printf("TESTBIT(x, 8) = %d\n", TESTBIT(x, 8) != 0);	// (추가) 1

	printf("Before CLEARBIT(x, 8), x = %x\n", x);
	CLEARBIT(x, 8);
	printf("After CLEARBIT(x, 8), x = %x\n", x);	// 1011
	printf("TESTBIT(x, 8) = %d\n", TESTBIT(x, 8) != 0);	// (추가) 0

	return 0;
}
