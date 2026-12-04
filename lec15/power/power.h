/*

 [개념 정리 - 헤더 파일]
 - power.c 에 있는 함수의 원형을 모아둔 파일
 - 쓰는 쪽(main.c)에서 #include "power.h"
     사용자가 만든 헤더 파일 : #include "power.h"   (" " 사용)
     컴파일러가 제공하는 헤더 : #include <stdio.h>  (< > 사용)
 - 헤더 파일을 사용하지 않으면 : 함수를 쓰는 모든 소스 파일에 원형을 일일이 적어야 함
   헤더 파일을 사용하면 : #include 한 줄이면 됨, 원형이 바뀌어도 헤더만 고치면 됨
 - #ifndef POWER_H ~ #define POWER_H ~ #endif : 중복 포함 막기 (student_h 폴더 참고)

*/

// power.c에 대한 헤더 파일
#ifndef POWER_H
#define POWER_H

double power(int x, int y);

#endif
