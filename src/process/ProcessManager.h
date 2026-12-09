#pragma once
#include "ProcessInfo.h"
#include <vector>
#include <Windows.h>

class ProcessManager {
public:
    bool EnumerateProcesses(std::vector<ProcessInfo>& processes);
    void DisplayProcesses(const std::vector<ProcessInfo>& processes);
    bool ChooseProcess(const std::vector<ProcessInfo>& processes, DWORD targetPID);
    bool ValidateProcessById(DWORD targetPID);
};
