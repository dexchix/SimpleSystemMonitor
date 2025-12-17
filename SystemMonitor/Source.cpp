#include <Windows.h>
#include <vector>
#include <string>
#include <psapi.h>
#include "Monitor.h"
#include "Render.h"
#pragma comment(lib, "psapi.lib")

Monitor g_monitor;
Render g_render;
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	const wchar_t CLASS_NAME[] = L"MonitoringWindowClass";

	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = CLASS_NAME;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

	RegisterClass(&wc);

	HWND hwnd = CreateWindowEx(
		0,
		CLASS_NAME,
		L"System Monitor - Реальные данные",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, 900, 700,
		NULL,
		NULL,
		hInstance,
		NULL
	);

	if (hwnd == NULL) {
		return 0;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg = {};
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}


LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
	case WM_DESTROY:
		KillTimer(hwnd, 1);
		PostQuitMessage(0);
		return 0;

	case WM_CREATE:
		g_render.CreateButtons(hwnd);
		SetTimer(hwnd, 1, 1000, NULL);

		g_monitor.CollectRaalSystemData();
		return 0;

	case WM_TIMER:
		g_monitor.CollectRaalSystemData();
		InvalidateRect(hwnd, NULL, TRUE);
		return 0;

	case WM_COMMAND:
		if (LOWORD(wParam) == 1) {
			g_monitor.CollectRaalSystemData();
			InvalidateRect(hwnd, NULL, TRUE);
		}
		else if (LOWORD(wParam) == 2) {
			g_monitor.m_cpuData.clear();
			g_monitor.m_memoryData.clear();
			g_monitor.m_diskData.clear();
			InvalidateRect(hwnd, NULL, TRUE);
		}
		return 0;

	case WM_PAINT: {
		g_render.RenderContent(hwnd, g_monitor.m_cpuData, g_monitor.m_memoryData, g_monitor.m_diskData);
		return 0;
	}
	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
