/*

 [개념 정리 - 이미지 파일(이진 파일) 읽어서 표시하기]
 - 그레이스케일 이미지 : 각 픽셀의 밝기(0~255)를 나타내는 숫자들로 이루어진 이진 파일
     256 x 256 이미지 -> 65536 바이트
 - fread(image, 1, 256 * 256, fp); : 1바이트짜리를 65536개 한 번에 읽음 (2차원 배열도 연속된 메모리)
 - SetPixel(hdc, x, y, RGB(red, green, blue)); : 화면에 점 하나 찍기 (Windows 전용)
     그레이스케일이라 red = green = blue = 밝기
 - 실행하려면 교재 자료의 lena(256x256).raw 파일을 d:\ 에 두어야 함 (경로는 \\ 로 씀)
 - 교재 코드 수정 : char 는 -128 ~ 127 이라 128 이상 밝기가 음수가 됨 -> unsigned char (0 ~ 255)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	HDC hdc = GetWindowDC(GetForegroundWindow());
	FILE* fp = fopen("d:\\lena(256x256).raw", "rb");	// 이진 읽기
	if (fp == NULL) {
		printf("Cannot open file lena.raw.");
		exit(1);
	}

	static unsigned char image[256][256];	// 밝기 0 ~ 255
	fread(image, 1, 256 * 256, fp);
	fclose(fp);

	int r, c;
	for (r = 0; r < 256; r++) {
		for (c = 0; c < 256; c++) {
			int red = image[r][c];
			int green = image[r][c];
			int blue = image[r][c];
			SetPixel(hdc, c, r, RGB(red, green, blue));	// (x, y) = (열, 행)
		}
	}

	return 0;
}
