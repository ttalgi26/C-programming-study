# Lec14 : 동적 메모리 (교재 13장) 개념 정리

슬라이드의 개념과 조각 코드 정리. 실행 가능한 예제는 같은 폴더의 `lec14-*.c` 참고 (교재처럼 **`.c`**).

---

## 1. 정적 vs 동적 메모리 할당 ⭐

| | 정적(static) 할당 | 동적(dynamic) 할당 |
|---|---|---|
| 시점 | 프로그램이 **시작되기 전에** 크기 결정 | 프로그램 **실행 도중에** 할당 |
| 예 | `int sarray[10];` | `p = (int *)malloc(10 * sizeof(int));` |
| 단점 / 장점 | 더 큰 입력은 처리 못 함, 작은 입력이면 **남은 공간 낭비** | **필요한 만큼만** 할당 → 메모리를 매우 효율적으로 사용 |
| 반납 | 자동 | 사용이 끝나면 **직접 반납** (`free`) |

- 동적 메모리 할당 절차 : **할당 요청(malloc) → 사용 → 반납(free)**

---

## 2. malloc() 과 free() ⭐

```c
#include <stdlib.h>

void *malloc(size_t size);   // size 바이트만큼 할당, 시작 주소 반환 (실패하면 NULL)
void free(void *ptr);        // ptr 이 가리키는 동적 메모리 블록을 반납
```
- `size_t` 는 부호 없는 정수 타입
- `malloc` 은 `void *` 를 반환 → 원하는 포인터형으로 **형변환** : `(char *)malloc(100)`
- **바이트 단위**라서 개수 × `sizeof` : `(int *)malloc(5 * sizeof(int))`
- 반드시 **NULL 검사** : `if (p == NULL) { printf("Memory allocation error\n"); exit(1); }`
- `free` 를 안 하면 **메모리 누수(memory leak)**

### 할당받은 메모리 사용
```c
int *pi = (int *)malloc(5 * sizeof(int));
*pi = 1;          // pi[0] = 1;
*(pi + 1) = 2;    // pi[1] = 2;   (포인터를 배열처럼, 9장)
```

---

## 3. 구조체 동적 생성 ⭐

```c
struct Book {
    int number;
    char title[100];
};

struct Book *p;
p = (struct Book *)malloc(2 * sizeof(struct Book));   // 구조체 2개
```

| 표현 | 같은 의미 |
|---|---|
| `p[0].number` | `(*p).number`, `p->number` |
| `p[1].number` | `(*(p + 1)).number`, `(p + 1)->number` |

- 교재 주석의 `(*p+1).number` 는 오타 → `(*(p+1)).number` 가 맞음
- 동적 구조체 배열(`lec14-dyn_struct.c`) : `scanf` 뒤에 `getchar();` 로 입력 버퍼의 줄바꿈 제거 → 그래야 다음 `gets_s` 가 빈 줄을 읽지 않음

---

## 4. 연결 리스트 (Mini Project)

- 배열은 크기 제한이 있지만, **연결 리스트**는 필요할 때 `malloc` 으로 노드를 만들어 연결 → 크기 제한 없음

```c
struct NODE {
    int data;              // 데이터
    struct NODE *link;     // 다음 노드의 주소 (마지막은 NULL)
};
```
```
head -> [10 | •] -> [20 | •] -> [30 | NULL]
```

---

## 교재 코드와 다른 점

| 파일 | 수정 이유 |
|---|---|
| `malloc2`, `malloc4` | 값을 넣기만 해서 결과 확인용 출력 추가 |
| `dyn_array` | `malloc` 용 `<stdlib.h>`, `scanf` 용 `_CRT_SECURE_NO_WARNINGS` 가 빠짐, NULL 검사 추가 |
| `dyn_array2` | 그대로 (VS 에서 `RAND_MAX` = 32767 이라 최대값 32757) |
| `linked_list` | 교재에 노드 구조체만 있어서 직접 작성 |

---

## 예제 파일 목록

| 파일 | 내용 |
|---|---|
| `lec14-malloc1.c` | `char` 1개 동적 할당 |
| `lec14-malloc2.c` | `int` 5개 동적 할당, `*(pi + 1)` |
| `lec14-dyn_array.c` | Lab : 사용자가 입력한 크기의 배열 |
| `lec14-dyn_array2.c` | Lab : 동적 배열을 난수로 채우고 최대값 |
| `lec14-malloc4.c` | 구조체 동적 생성 |
| `lec14-dyn_struct.c` | Lab : 동적 구조체 배열 (영화 정보) |
| `lec14-dyn_struct_file.c` | 위 영화 예제 + `movies.txt` 파일 저장 (`fopen` "a" + `fprintf`) |
| `lec14-linked_list.c` | Mini Project : 연결 리스트 |
