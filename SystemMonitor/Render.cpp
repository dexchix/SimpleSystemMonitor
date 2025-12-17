#include <string>
#include "Render.h"


void Render::CreateButtons(HWND& hwnd) {
	CreateWindow(
		L"BUTTON", L"Обновить сейчас",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
		50, 50, 120, 30,
		hwnd, (HMENU)1, NULL, NULL
	);

	CreateWindow(L"BUTTON", L"Сбросить графики",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
		180, 50, 120, 30,
		hwnd, (HMENU)2, NULL, NULL);
}

void Render::RenderContent(HWND& hwnd, std::vector<int>& cpuData, std::vector<int>& ramData, std::vector<int>& diskData) {
	PAINTSTRUCT ps;
	HDC hdc = BeginPaint(hwnd, &ps);

	TextOut(hdc, 50, 100, L"Графика загрузки системы в реальном времени", 42);

	RECT chartRect = { 50, 130, 800, 450 };
	Rectangle(hdc, chartRect.left, chartRect.top, chartRect.right, chartRect.bottom);

	DrawGrid(hdc, 50, 130, 750, 320);
	DrawChart(hdc, cpuData, 50, 130, 750, 320, RGB(255, 0, 0));
	DrawChart(hdc, ramData, 50, 130, 750, 320, RGB(0, 0, 255));
	DrawChart(hdc, diskData, 50, 130, 750, 320, RGB(0, 150, 0));

	TextOut(hdc, 50, 460, L"Красный: CPU (%)", 16);
	TextOut(hdc, 200, 460, L"Синий: Память (%)", 17);
	TextOut(hdc, 350, 460, L"Зеленый: Диск C: (%)", 20);

	// Выводим текущие значения
	if (!cpuData.empty() && !ramData.empty() && !diskData.empty()) {
		std::wstring status = L"Текущие значения - CPU: " +
			std::to_wstring(cpuData.back()) + L"%, " +
			L"Память: " + std::to_wstring(ramData.back()) + L"%, " +
			L"Диск C: " + std::to_wstring(diskData.back()) + L"%";
		TextOut(hdc, 50, 490, status.c_str(), status.length());
	}

	std::wstring dataInfo = L"Точек данных: " + std::to_wstring(cpuData.size());
	TextOut(hdc, 50, 520, dataInfo.c_str(), dataInfo.length());

	EndPaint(hwnd, &ps);
}

void Render::DrawGrid(HDC hdc, int x, int y, int w, int h) {
	HPEN hGridPen = CreatePen(PS_SOLID, 1, RGB(200, 200, 200));
	HPEN hOldPen = (HPEN)SelectObject(hdc, hGridPen);

	for (int i = 1; i < 10; i++) {
		int xPos = x + (i * w) / 10;
		MoveToEx(hdc, xPos, y, NULL);
		LineTo(hdc, xPos, y + h);
	}

	for (int i = 1; i < 5; i++) {
		int yPos = y + (i * h) / 5;
		MoveToEx(hdc, x, yPos, NULL);
		LineTo(hdc, x + w, yPos);
	}

	SelectObject(hdc, hOldPen);
	DeleteObject(hGridPen);
}

void Render::DrawChart(HDC hdc, const std::vector<int>& data, int x, int y, int w, int h, COLORREF color) {
	if (data.size() < 2) return;

	HPEN hPen = CreatePen(PS_SOLID, 2, color);
	HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

	for (size_t i = 0; i < data.size() - 1; i++) {
		int x1 = x + (int)((i * w) / (data.size() - 1));
		int y1 = y + h - (data[i] * h) / 100;
		int x2 = x + (int)(((i + 1) * w) / (data.size() - 1));
		int y2 = y + h - (data[i + 1] * h) / 100;

		MoveToEx(hdc, x1, y1, NULL);
		LineTo(hdc, x2, y2);
	}

	SelectObject(hdc, hOldPen);
	DeleteObject(hPen);
}
