/*

 [과제 5. 다중 소스 - 헤더 파일]
 - cirarea.c 에 있는 함수의 원형을 모아둔 파일
 - main.c 에서 #include "cirarea.h" 로 포함 (내가 만든 헤더는 큰따옴표)
 - #ifndef ~ #define ~ #endif : 헤더 중복 포함 방지

*/

#ifndef CIRAREA_H
#define CIRAREA_H

double circle_area(double r);	// 반지름 r 인 원의 면적을 반환

#endif
