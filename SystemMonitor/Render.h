#include <Windows.h>
#include <vector>
#pragma once

class Render
{
public:
	void CreateButtons(HWND& hwnd);
	void RenderContent(HWND& hwnd, std::vector<int>& cpuData, std::vector<int>& ramData, std::vector<int>& diskData);
private:
	void DrawGrid(HDC hdc, int x, int y, int w, int h);
	void DrawChart(HDC hdc, const std::vector<int>& data, int x, int y, int w, int h, COLORREF color);
};

