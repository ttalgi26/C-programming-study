/*

 [개념 정리 - 별도의 256 x 256 창에 이미지 표시 (docx 버전)]
 - 수업 자료 docx (lena256) 에 있던 코드를 그대로 옮김 (교재 범위 밖, 참고용)
 - lec13-imagedisp_window.c 와 구조는 같음 : 이미지 읽기 -> 창 만들기 -> WM_PAINT 에서 SetPixel
 - lec13-imagedisp_window.c 와 다른 점
     perror(path) 로 파일 열기 실패 원인까지 출력
     fread 가 읽은 바이트 수를 검사 (65536 보다 작으면 종료)
     RegisterClassW / CreateWindowW 실패 시 GetLastError() 오류 번호 출력
     W(유니코드) 버전 Win32 함수 사용 (L"..." 문자열)
     #pragma comment(lib, ...) 로 user32, gdi32 라이브러리를 코드에서 직접 연결
     static 전역 배열, sizeof image 로 크기 계산
 - 파일 경로가 c:\lena(256x256).raw -> 다운로드 폴더 파일을 쓰려면
   "C:\\Users\\user\\Downloads\\Lena(256x256).raw" 로 바꿔야 함
 - 창의 X 버튼을 누르면 종료

*/

#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256

static unsigned char image[IMAGE_HEIGHT][IMAGE_WIDTH];

static LRESULT CALLBACK ImageProc(HWND hwnd, UINT msg,
	WPARAM wParam, LPARAM lParam)
{
	PAINTSTRUCT ps;
	HDC hdc;
	int r, c;
	int gray;

	switch (msg) {
	case WM_PAINT:
		hdc = BeginPaint(hwnd, &ps);
		for (r = 0; r < IMAGE_HEIGHT; r++) {
			for (c = 0; c < IMAGE_WIDTH; c++) {
				gray = image[r][c];
				SetPixel(hdc, c, r, RGB(gray, gray, gray));
			}
		}
		EndPaint(hwnd, &ps);
		return 0;

	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int main(void)
{
	const char* path = "c:\\lena(256x256).raw";
	FILE* fp;
	size_t count;
	WNDCLASSW wc = { 0 };
	RECT rect = { 0, 0, IMAGE_WIDTH, IMAGE_HEIGHT };
	DWORD style = WS_CAPTION | WS_SYSMENU;
	HWND hwnd;
	MSG msg;
	int result;

	/* 1. Read the RAW image. */
	fp = fopen(path, "rb");
	if (fp == NULL) {
		perror(path);
		return 1;
	}
	count = fread(image, 1, sizeof image, fp);
	fclose(fp);
	if (count != sizeof image) {
		printf("File too small: read %zu of %zu bytes.\n",
			count, sizeof image);
		return 1;
	}

	/* 2. Create the image window. */
	wc.lpfnWndProc = ImageProc;
	wc.hInstance = GetModuleHandleW(NULL);
	wc.lpszClassName = L"RawImageClass";
	if (!RegisterClassW(&wc)) {
		printf("RegisterClass failed: %lu\n", GetLastError());
		return 1;
	}

	AdjustWindowRect(&rect, style, FALSE);
	hwnd = CreateWindowW(
		wc.lpszClassName, L"Lena RAW", style,
		CW_USEDEFAULT, CW_USEDEFAULT,
		rect.right - rect.left, rect.bottom - rect.top,
		NULL, NULL, wc.hInstance, NULL
	);
	if (hwnd == NULL) {
		printf("CreateWindow failed: %lu\n", GetLastError());
		return 1;
	}

	/* 3. Show the image until the user closes the window. */
	ShowWindow(hwnd, SW_SHOW);
	UpdateWindow(hwnd);

	while ((result = GetMessageW(&msg, NULL, 0, 0)) > 0) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
	return result == -1 ? 1 : 0;
}
