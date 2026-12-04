/*

 [개념 정리 - 헤더 파일 중복 포함 막기] (#ifndef)
 - 헤더 파일이 실수로 두 번 포함되면 struct STUDENT 가 두 번 정의되어 컴파일 오류
 - #ifndef STUDENT_H : STUDENT_H 가 정의되어 있지 않으면 (= 처음 포함될 때만)
     #define STUDENT_H 로 정의하고 내용을 포함
   두 번째 포함될 때는 STUDENT_H 가 이미 정의되어 있으므로 #endif 까지 건너뜀
 - 이 세 줄(#ifndef / #define / #endif)을 빼면 main.c 가 컴파일 에러 (redefinition)

*/

#ifndef STUDENT_H
#define STUDENT_H

struct STUDENT {
	int number;
	char name[10];
};

#endif
