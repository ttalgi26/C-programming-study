# Lec13 : 파일 입출력 (교재 12장) 개념 정리

슬라이드의 개념과 조각 코드 정리. 실행 가능한 예제는 같은 폴더의 `lec13-*.c` 참고 (교재처럼 **`.c`**).
`lec13-fputc.c` → `lec13-fgetc.c`, `lec13-binary1.c` → `lec13-binary2.c` 처럼 **쓰는 예제를 먼저 실행**해야 읽는 예제가 동작함.

---

## 1. 스트림 ⭐

- **스트림(stream)** : 입력과 출력을 **바이트(byte)들의 흐름**으로 생각하는 것
- 스트림에는 기본적으로 **버퍼**가 포함되어 있음
- 표준 입출력 스트림 : 프로그래머가 만들지 않아도 **자동으로 생성**됨

| 이름 | 스트림 | 연결 장치 |
|---|---|---|
| `stdin` | 표준 입력 스트림 | 키보드 |
| `stdout` | 표준 출력 스트림 | 모니터 화면 |
| `stderr` | 표준 오류 스트림 | 모니터 화면 |

- 오류 메시지는 `fprintf(stderr, "Cannot open file.\n");` 로 출력

---

## 2. 파일의 개념과 유형 ⭐

- C 에서 파일은 **일련의 연속된 바이트**. 바이트를 어떻게 해석하느냐는 프로그래머의 책임

| | 텍스트 파일 | 이진 파일 |
|---|---|---|
| 저장 방식 | 모든 데이터가 **아스키 코드로 변환**되어 저장 | 컴퓨터가 데이터를 표현하는 방식 **그대로** 저장 |
| 사람이 읽기 | 가능 | 불가능 (특정 프로그램만 판독) |
| 구성 | 연속적인 **라인**들 | 라인으로 분리되지 않음 |
| 예 | C 소스 파일, 메모장 파일 | 실행 파일, 사운드 파일, 이미지 파일 |

---

## 3. 파일 열기·닫기 ⭐

- 순서 : **파일 열기 → 읽기/쓰기 → 파일 닫기**
- 디스크 파일은 **FILE 구조체**로 접근, 그것을 가리키는 포인터 = **파일 포인터**

```c
FILE *fp;
fp = fopen("test.txt", "w");   // FILE *fopen(const char *name, const char *mode);
if (fp == NULL) { ... }        // 실패하면 NULL
fclose(fp);                    // int fclose(FILE *stream);
```

| 모드 | 설명 |
|---|---|
| `"r"` | 읽기 모드 (파일의 처음부터 읽음) |
| `"w"` | 쓰기 모드로 생성. 없으면 생성, **있으면 기존 내용이 지워짐** |
| `"a"` | 추가 모드. 있으면 **끝에 추가**, 없으면 새로 만듦 |
| `"rb"` `"wb"` `"ab"` | 위 모드 + **이진 파일** 모드 |

---

## 4. 파일 입출력 함수 ⭐

| 종류 | 함수 | 설명 |
|---|---|---|
| 문자 단위 | `fputc(c, fp)` | 문자 c 를 fp 에 씀 |
| | `fgetc(fp)` | 문자 하나를 읽어 반환, 끝이면 **EOF** |
| 줄 단위 | `fputs(s, fp)` | 문자열 s 를 fp 에 씀 (줄바꿈 자동 X) |
| | `fgets(s, n, fp)` | 한 줄을 읽어 s 에 저장, 끝이면 `NULL` |
| 형식화 | `fprintf(fp, format, ...)` | printf 처럼 파일에 출력 |
| | `fscanf(fp, format, ...)` | scanf 처럼 파일에서 입력 |
| 이진 | `fwrite(buf, size, count, fp)` | size 바이트짜리 count 개 씀 |
| | `fread(buf, size, count, fp)` | size 바이트짜리 count 개 읽음 (읽은 개수 반환) |

```
키보드 --scanf()-->  프로그램  --printf()-->  화면
파일   --fscanf()--> 프로그램  --fprintf()--> 파일     (앞의 f = file)
```

### fgetc 와 EOF
```c
int c;                               // int 로 선언! (EOF = -1 을 구별하려고)
while ((c = fgetc(fp)) != EOF)       // 읽기 -> 대입 -> 비교 (괄호 주의)
    putchar(c);
```

### 이진 파일 읽기·쓰기
```c
int x = 123456;
fwrite(&x, sizeof(int), 1, fp);      // 정수 1개 쓰기
fread(&x, sizeof(int), 1, fp);       // 정수 1개 읽기
int buffer[10];
fread(buffer, sizeof(int), 10, fp);  // 정수 10개 읽기
```
- 정수 123456 → 텍스트로는 `'1''2''3''4''5''6'` 6바이트 / 이진으로는 int 4바이트 그대로

---

## 5. 임의 접근 ⭐

- **순차 접근** : 처음부터 순서대로 읽기/쓰기
- **임의 접근** : 파일의 **어느 위치에서든** 읽기/쓰기
- 파일 포인터(위치 표시자) : 읽기/쓰기가 현재 어디서 이루어지는지 나타냄

```c
int fseek(FILE *fp, long offset, int origin);   // origin 에서 offset 바이트 이동
long ftell(FILE *fp);                           // 현재 위치
```

| 상수 | 값 | 설명 |
|---|---|---|
| `SEEK_SET` | 0 | 파일의 시작 |
| `SEEK_CUR` | 1 | 현재 위치 |
| `SEEK_END` | 2 | 파일의 끝 |

```c
fseek(fp, 0L, SEEK_SET);     // 파일의 처음으로
fseek(fp, 0L, SEEK_END);     // 파일의 끝으로
fseek(fp, 100L, SEEK_SET);   // 처음에서 100바이트
fseek(fp, 50L, SEEK_CUR);    // 현재 위치에서 50바이트
fseek(fp, -20L, SEEK_END);   // 끝에서 20바이트 앞으로
```
- **파일 크기** : `fseek(fp, 0, SEEK_END); length = ftell(fp);`
- `"This is an house."` 에서 `fseek(fp, 11, SEEK_SET); fputs("apple", fp);` → `"This is an apple."`

---

## 교재 코드와 다른 점

| 파일 | 수정 이유 |
|---|---|
| `file_open` | 열기에 실패(NULL)해도 `fclose` 를 호출해서 프로그램이 죽음 → 성공했을 때만 닫기 |
| `fputc` (교재 제목 fputs.c), `fgetc`, `fseek2`, `binary1` | `exit()` 를 쓰는데 `<stdlib.h>` 가 빠짐 |
| `fgets` | `strlen` 용 `<string.h>` 추가, 줄바꿈과 다시 읽기(fgets) 부분 추가 |
| `score3` | `int` 를 `%f` 로 입력, 줄바꿈 없음, `getche` VS 에러(C4996), `'N'` 미처리 → `double`·`%lf`, `"\n"`, `_getche`, `'N'` 검사 |
| `binary1` | `fclose` 추가 |
| `binary2` | 5개만 저장했는데 10개 출력 → `fread` 가 읽은 개수만 출력 |
| `imagedisp` | `char` 는 128 이상이 음수 → `unsigned char` (Windows 전용, `d:\lena(256x256).raw` 필요) |
| `fseek1` | lena 파일 대신 `alphabet.txt` 로 바로 실행 가능하게, `long` 은 `%ld` |

---

## 예제 파일 목록

| 파일 | 내용 |
|---|---|
| `lec13-file_open.c` | `fopen` / `fclose` 기본 |
| `lec13-fputc.c` | 문자 단위 쓰기 (alphabet.txt 생성) |
| `lec13-fgetc.c` | 문자 단위 읽기, EOF |
| `lec13-fgets.c` | 줄 단위 쓰기·읽기 (`fputs`, `fgets`) |
| `lec13-fcopy1.c` | Lab : 텍스트 파일 복사 |
| `lec13-fprintf.c` | 형식화된 출력, `"a"` 모드 (교재 ex1.c) |
| `lec13-score3.c` | Lab : 성적을 파일에 기록 |
| `lec13-binary1.c` | 이진 파일 쓰기 `fwrite` |
| `lec13-binary2.c` | 이진 파일 읽기 `fread` |
| `lec13-imagedisp.c` | Lab : 이미지 파일 표시 (Windows) |
| `lec13-imagedisp_window.c` | (참고) 별도의 256×256 창을 만들어 이미지 표시 (Win32 API, 교재 범위 밖) |
| `lec13-imagedisp_window2.c` | (참고) 위와 같은 창 표시, 수업 자료 docx 버전 (오류 검사 강화, W 버전 API) |
| `Lena256x256.raw` | 이미지 예제용 그레이스케일 이미지 (256×256, 65536 바이트) |
| `lec13-fseek1.c` | `fseek` + `ftell` 로 파일 크기 |
| `lec13-fseek2.c` | `fseek` 로 파일 중간 수정 |
| `lec13-file_encrypt.c` | Mini Project : XOR 파일 암호화 |

---

## 이미지 파일 `Lena256x256.raw` 사용법

- 예제 코드의 `fopen` 경로를 이 파일 위치로 바꿔서 사용
  - VS 프로젝트 폴더(`.c` 파일이 있는 폴더)에 복사하면 이름만 써도 됨 : `fopen("Lena256x256.raw", "rb")`
  - 다른 곳에 두면 전체 경로, `\\` 두 번 : `fopen("C:\\Users\\user\\Downloads\\Lena256x256.raw", "rb")`
- `.gitattributes` 에 `*.raw binary` 를 넣어 두어서 Windows 에서 내려받아도 파일이 깨지지 않음
