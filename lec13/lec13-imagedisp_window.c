/*

 [개념 정리 - 별도의 256 x 256 창을 만들어서 이미지 표시하기] (lec13-imagedisp.c 확장)
 - 교재 imagedisp.c 는 콘솔 창 위에 SetPixel 로 그려서
   Windows 터미널에서는 바로 지워지거나 다른 창에 그려지는 문제가 있음
   -> 이 코드는 Win32 API 로 "내 창" 을 직접 만들어서 그 안에 그림 (교재 범위 밖, 참고용)
 - 순서
     1) 이미지 파일을 image[256][256] 에 읽기 (교재와 같음)
     2) 창 클래스 등록 (RegisterClassA) : 창이 받는 메시지를 처리할 함수(WndProc) 지정
     3) 창 만들기 (CreateWindowA) : AdjustWindowRect 로 "그림 영역" 이 정확히 256 x 256 이 되게 크기 계산
     4) 메시지 루프 (GetMessage -> DispatchMessage) : 창을 닫을 때까지 반복
 - WM_PAINT : 창을 다시 그려야 할 때마다 오는 메시지
     -> 여기서 SetPixel 로 그리므로 창을 가렸다가 다시 보여도 그림이 다시 그려짐 (지워지지 않음)
 - 창의 X 버튼을 누르면 WM_DESTROY -> PostQuitMessage -> 메시지 루프 종료 -> 프로그램 끝
 - 파일 경로는 \\ 두 번 (이스케이프 시퀀스)
 - .c / .cpp 둘 다 컴파일됨, 콘솔 프로젝트 그대로 사용 가능

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define W 256
#define H 256

unsigned char image[H][W];	// 전역 변수 : WndProc 에서도 사용 (0 ~ 255 밝기)

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (msg == WM_PAINT) {	// 창을 그려야 할 때
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hwnd, &ps);	// 창의 그림 영역 DC
		int r, c;

		for (r = 0; r < H; r++) {
			for (c = 0; c < W; c++) {
				int v = image[r][c];
				SetPixel(hdc, c, r, RGB(v, v, v));	// (x, y) = (열, 행)
			}
		}

		EndPaint(hwnd, &ps);
		return 0;
	}
	if (msg == WM_DESTROY) {	// X 버튼으로 창을 닫으면
		PostQuitMessage(0);	// 메시지 루프 종료
		return 0;
	}
	return DefWindowProcA(hwnd, msg, wParam, lParam);	// 나머지는 기본 처리
}

int main(void)
{
	// 1) 이미지 파일 읽기
	FILE* fp = fopen("C:\\Users\\user\\Downloads\\Lena(256x256).raw", "rb");
	if (fp == NULL) {
		printf("Cannot open file lena.raw");
		exit(1);
	}
	fread(image, 1, W * H, fp);
	fclose(fp);

	// 2) 창 클래스 등록
	HINSTANCE hInst = GetModuleHandle(NULL);
	WNDCLASSA wc = { 0 };
	wc.lpfnWndProc = WndProc;	// 메시지 처리 함수
	wc.hInstance = hInst;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wc.lpszClassName = "ImageWindow";
	RegisterClassA(&wc);

	// 3) 그림 영역이 256 x 256 이 되도록 창 크기 계산 후 창 만들기
	RECT rc = { 0, 0, W, H };
	DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;	// 크기 조절 X
	AdjustWindowRect(&rc, style, FALSE);	// 제목 표시줄, 테두리 크기만큼 늘림

	HWND hwnd = CreateWindowA("ImageWindow", "Lena 256x256", style,
		CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top,
		NULL, NULL, hInst, NULL);
	if (hwnd == NULL) {
		printf("Cannot create window.\n");
		exit(1);
	}
	ShowWindow(hwnd, SW_SHOW);
	UpdateWindow(hwnd);	// 바로 WM_PAINT 보내서 그리기

	// 4) 메시지 루프 : 창을 닫을 때까지
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}
