#include <Windows.h>
#include <vector>
#include <psapi.h>

class Monitor {
public:
	void CollectRaalSystemData();
	std::vector<int> m_cpuData;
	std::vector<int> m_memoryData;
	std::vector<int> m_diskData;
private:
	int GetCurrentCPUUsage();
	int GetCurrentMemoryUsage();
	int GetCurrentDiskUsage();
};