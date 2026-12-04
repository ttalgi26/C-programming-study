# Lec15 : 전처리와 분할 컴파일 (교재 14장) 개념 정리

슬라이드의 개념과 조각 코드 정리. 실행 가능한 예제는 같은 폴더의 `lec15-*.c` 와 하위 폴더 참고 (교재처럼 **`.c`**).
하위 폴더(`power/`, `student_h/`, `extern_var/`)는 **VS 한 프로젝트에 폴더 안 파일을 모두 추가**해야 실행됨.

---

## 1. 전처리기 ⭐

- **전처리기(preprocessor)** : **컴파일하기에 앞서서** 소스 파일을 처리하는 컴파일러의 한 부분
- `#` 으로 시작하는 지시자들을 처리 (`#include` 도 전처리기 지시어)

| 지시어 | 의미 |
|---|---|
| `#define` | 매크로 정의 |
| `#include` | 파일 포함 |
| `#undef` | 매크로 정의 해제 |
| `#if`, `#else`, `#endif` | 조건에 따른 컴파일 |
| `#ifdef`, `#endif` | 매크로가 **정의되어 있는** 경우 컴파일 |
| `#ifndef`, `#endif` | 매크로가 **정의되어 있지 않은** 경우 컴파일 |
| `#line` | 행번호 출력 |

---

## 2. 단순 매크로 ⭐

- 형식 : `#define 매크로 텍스트` → 전처리기가 소스의 매크로를 **텍스트로 그대로 바꿈**

```c
#define PI        3.141592        // 원주율
#define EPS       1.0e-9          // 실수의 계산 한계
#define DIGITS    "0123456789"    // 문자 상수 정의
#define MAX_SIZE  100
#define and       &&              // && 를 and 로 (lec15-macro_lab1.c)
```

### `#define` vs `typedef` (참고)
```c
#define uchar unsigned char       // 전처리기 : 기계적인 텍스트 치환
typedef unsigned char UCHAR;      // 컴파일러 : 새로운 자료형을 정의
```
- 비슷해 보이지만 `typedef` 는 컴파일러가 그 의미를 알고 있음 → **새 자료형은 `typedef` 를 쓰는 편이 좋음**

---

## 3. 함수 매크로 ⭐

```c
#define SUM(x, y)          ((x) + (y))
#define AVERAGE(x, y, z)   (((x) + (y) + (z)) / 3)
#define SQUARE(x)          ((x) * (x))
#define MIN(x, y)          ((x) < (y) ? (x) : (y))
#define ABS(x)             ((x) > 0 ? (x) : -(x))
```
- 자료형이 없어서 `SQUARE(7)`(정수), `SQUARE(1.23)`(실수) 모두 가능

### ⚠️ 주의할 점
| 실수 | 결과 |
|---|---|
| `#define SQUARE(x) x*x` → `SQUARE(a+b)` | `a+b*a+b` 로 치환 → **매개변수는 반드시 괄호로** |
| `SQUARE(++x)` | `((++x) * (++x))` → x 가 두 번 증가, **논리 오류** |
| 교재 `#define MAX(x,y) ((x) > (y)) ? (x) : (y)` | 전체를 괄호로 안 감싸서 `2 * MAX(a, b)` 같은 수식에서 틀림 |
| 교재 `#define CIRCLE_AREA(r) (PI*r*r)` | `CIRCLE_AREA(2 + 3)` → `PI*2 + 3*2 + 3` (틀림) |

### 장단점
| 장점 | 단점 |
|---|---|
| 함수 호출 단계가 필요 없어 **실행 속도가 빠르다** | **소스 코드의 길이가 길어진다** |

→ **간단한 기능은 매크로**를 사용

### 비트 조작 매크로 (`lec15-bit_macro.c`)
```c
#define SETBIT(x, n)   ((x) |= (1<<(n)))    // n 번 비트를 1
#define CLEARBIT(x, n) ((x) &= ~(1<<(n)))   // n 번 비트를 0
#define TESTBIT(x, n)  ((x) & (1<<(n)))     // n 번 비트 검사
```
- `x = 0x1011` → `SETBIT(x, 8)` → `0x1111` → `CLEARBIT(x, 8)` → `0x1011`

---

## 4. 조건부 컴파일 ⭐

### `#ifdef`
```c
#define DEBUG                         // 이 줄을 //#define DEBUG 로 주석 처리하면
int average(int x, int y)
{
#ifdef DEBUG
    printf("x=%d, y=%d\n", x, y);     // -> 이 줄이 컴파일에 포함되지 않음
#endif
    return (x + y) / 2;
}
```
- 하나의 소스로 리눅스/윈도우즈 버전 만들기 → `lec15-macro3.c`

### `#if`
- 조건은 **상수**여야 하고 논리·관계 연산자 사용 가능
```c
#if (DEBUG == 1)       // DEBUG 값이 1 이면 컴파일
#if (VERSION > 3)      // 버전이 3 이상이면 컴파일
#if NATION == 1 ... #elif NATION == 2 ... #else ... #endif
#if 0                  // 코드 덩어리를 통째로 주석 처리
...
#endif
```

### 헤더 파일 중복 포함 막기 (`student_h/`)
```c
#ifndef STUDENT_H      // 처음 포함될 때만
#define STUDENT_H
struct STUDENT { int number; char name[10]; };
#endif
```
- 실수로 `#include "student.h"` 를 두 번 써도 두 번째는 건너뜀 → 구조체 중복 정의 오류 방지

---

## 5. 다중 소스 파일 (분할 컴파일) ⭐

| 단일 소스 파일 | 다중 소스 파일 |
|---|---|
| 파일의 크기가 너무 커진다 | 서로 관련된 코드만 모아서 하나의 소스 파일로 |
| 소스 파일을 다시 사용하기 어려움 | 소스 파일을 **재사용하기 간편** |

```
power.c ──컴파일──> power.obj ──┐
                                ├──링크──> main.exe
main.c  ──컴파일──> main.obj  ──┘
```

- **헤더 파일** : 함수 원형을 모아 둔 파일 → `#include "power.h"`
  - 사용자가 만든 헤더 : `#include "power.h"` (**큰따옴표**)
  - 컴파일러가 제공하는 헤더 : `#include <stdio.h>` (**꺾쇠**)
  - 헤더를 안 쓰면 함수를 쓰는 모든 소스 파일에 원형을 일일이 적어야 함

### 외부 변수 `extern` (`extern_var/`)
```c
// main.c
double gx, gy;              // 전역 변수 정의

// power.c
extern double gx, gy;       // 외부 소스 파일에 선언된 변수를 사용
```

---

## 6. main() 함수의 인수 ⭐

```c
int main(int argc, char *argv[])   // argc : 인수 개수, argv : 인수 문자열 배열
```
```
C:\cprogram> mainarg src dst
  argc = 3
  argv[0] = "mainarg"   (프로그램 이름)
  argv[1] = "src"
  argv[2] = "dst"
```
- **중간점검** : `argv[0]` 에는 **프로그램 이름** / `C>test a b c` → `argc = 4`, `argv[0]="test"`, `argv[1]="a"`, `argv[2]="b"`, `argv[3]="c"`
- VS 에서 인수 주기 : 프로젝트 속성 → 디버깅 → **명령 인수**

---

## 교재 코드와 다른 점

| 파일 | 수정 이유 |
|---|---|
| `macro3` | VS 에서 LINUX 쪽 `scanf` 가 에러(C4996) → `_CRT_SECURE_NO_WARNINGS` 추가 |
| `bit_macro` | `TESTBIT` 사용 예 추가 |
| `power/power.c` | 교재에 `return 0; }` 가 한 번 더 들어간 오타 (컴파일 에러) → 정리 |
| `if`, `student_h/`, `extern_var/` | 교재에 조각 코드만 있어서 실행할 수 있게 작성 |
| `calendar` | Mini Project : 교재에 설명만 있어서 직접 작성 (`#define KOREAN` 으로 한국어 버전) |

---

## 예제 파일 목록

| 파일 | 내용 |
|---|---|
| `lec15-macro_lab1.c` | Lab : `&&` 를 `and` 로 (단순 매크로) |
| `lec15-macro1.c` | 함수 매크로 `SQUARE`, `SQUARE(++x)` 논리 오류 |
| `lec15-bit_macro.c` | Lab : 비트 조작 매크로 |
| `lec15-macro3.c` | `#ifdef` 로 리눅스/윈도우즈 버전 |
| `lec15-func_macro.c` | Lab : 매크로로 원의 면적, `DEBUG` |
| `lec15-if.c` | `#if`, `#elif`, `#if 0` |
| `lec15-mainarg.c` | `main(int argc, char *argv[])` |
| `lec15-calendar.c` | Mini Project : 달력 (`<time.h>`, 언어 버전) |
| `power/` | 다중 소스 파일 : `main.c` + `power.c` + `power.h` |
| `student_h/` | Lab : 헤더 파일 중복 포함 막기 |
| `extern_var/` | 다중 소스 파일에서 `extern` 외부 변수 |
