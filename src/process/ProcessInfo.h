#pragma once
#include <Windows.h>
#include <string>

class ProcessInfo {
public:
    DWORD processId;
    DWORD parentProcessId;
    DWORD threadCount;
    std::wstring processName;

    ProcessInfo(
        DWORD processId,
        const std::wstring& processName,
        DWORD parentProcessId,
        DWORD threadCount
    )
        : processId(processId),
          processName(processName),
          parentProcessId(parentProcessId),
          threadCount(threadCount)
    {
    }
};
