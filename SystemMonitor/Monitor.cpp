#include <Windows.h>
#include <vector>
#include <psapi.h>
#include "Monitor.h"

#pragma comment(lib, "psapi.lib")

ULONGLONG g_previousTotalTicks = 0;
ULONGLONG g_previousIdleTicks = 0;
const int MAX_DATA_POINTS = 50;

void Monitor::CollectRaalSystemData() {
	int cpuUsage = GetCurrentCPUUsage();
	int memoryUsage = GetCurrentMemoryUsage();
	int diskUsage = GetCurrentDiskUsage();

	if (cpuUsage >= 0 && cpuUsage <= 100) {
		m_cpuData.push_back(cpuUsage);
	}

	if (memoryUsage >= 0 && memoryUsage <= 100) {
		m_memoryData.push_back(memoryUsage);
	}

	if (diskUsage >= 0 && diskUsage <= 100) {
		m_diskData.push_back(diskUsage);
	}

	if (m_cpuData.size() > MAX_DATA_POINTS) m_cpuData.erase(m_cpuData.begin());
	if (m_memoryData.size() > MAX_DATA_POINTS) m_memoryData.erase(m_memoryData.begin());
	if (m_diskData.size() > MAX_DATA_POINTS) m_diskData.erase(m_diskData.begin());
}

int Monitor::GetCurrentCPUUsage() {
	FILETIME idleTime, kernelTime, userTime;

	if (GetSystemTimes(&idleTime, &kernelTime, &userTime)) {
		ULARGE_INTEGER idle, kernel, user;

		idle.LowPart = idleTime.dwLowDateTime;
		idle.HighPart = idleTime.dwHighDateTime;

		kernel.LowPart = kernelTime.dwLowDateTime;
		kernel.HighPart = kernelTime.dwHighDateTime;

		user.LowPart = userTime.dwLowDateTime;
		user.HighPart = userTime.dwHighDateTime;

		ULONGLONG totalTicks = kernel.QuadPart + user.QuadPart;
		ULONGLONG idleTicks = idle.QuadPart;

		if (g_previousTotalTicks != 0 && g_previousIdleTicks != 0) {
			ULONGLONG totalDiff = totalTicks - g_previousTotalTicks;
			ULONGLONG idleDiff = idleTicks - g_previousIdleTicks;

			if (totalDiff > 0) {
				int cpuUsage = (int)((totalDiff - idleDiff) * 100 / totalDiff);
				g_previousTotalTicks = totalTicks;
				g_previousIdleTicks = idleTicks;
				return cpuUsage;
			}
		}

		g_previousIdleTicks = idleTicks;
		g_previousTotalTicks = totalTicks;
	}
	return 0;
}

int Monitor::GetCurrentMemoryUsage() {
	MEMORYSTATUSEX memInfo;
	memInfo.dwLength = sizeof(MEMORYSTATUSEX);

	if (GlobalMemoryStatusEx(&memInfo)) {
		DWORDLONG totalPhysMem = memInfo.ullTotalPhys;
		DWORDLONG usedPhysMem = totalPhysMem - memInfo.ullAvailPhys;

		return (int)((usedPhysMem * 100) / totalPhysMem);
	}
	return 0;
}

int Monitor::GetCurrentDiskUsage() {
	ULARGE_INTEGER freeBytes, totalBytes, totalFreeBytes;

	if (GetDiskFreeSpaceEx(L"C:", &freeBytes, &totalBytes, &totalFreeBytes)) {
		DWORDLONG usedSpace = totalBytes.QuadPart - freeBytes.QuadPart;
		return (int)((usedSpace * 100) / totalBytes.QuadPart);
	}
	return 0;
}