/*

 [개념 정리 - 헤더 파일]
 - 다른 소스 파일(power.c)에 있는 함수를 쓰려면 함수 원형을 알려줘야 함
   -> 함수 원형을 헤더 파일(.h)에 모아두고, 쓰는 쪽에서 #include "power.h"
 - #include <stdio.h>  : 시스템 헤더 (< >)
   #include "power.h"  : 내가 만든 헤더 (" ") -> 현재 폴더에서 먼저 찾음
 - #ifndef ~ #define ~ #endif : 같은 헤더가 두 번 포함되는 것을 막음 (전처리기)

*/

#ifndef POWER_H
#define POWER_H

double power(int x, int y);	// 함수 원형

#endif
