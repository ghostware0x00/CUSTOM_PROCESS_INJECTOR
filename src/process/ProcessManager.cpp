#include "ProcessManager.h"
#include <iostream>
#include <iomanip>
#include <tlhelp32.h>

bool ProcessManager::ValidateProcessById(DWORD targetPID) {
    HANDLE h1 = OpenProcess(
        PROCESS_QUERY_LIMITED_INFORMATION,
        FALSE,
        targetPID
    );
    if (h1 == NULL) {
        DWORD error = GetLastError();
        std::wcout << L"[*] Could not access the process\n";
        std::wcout << L"Error status code: " << error << std::endl;
        return false;
    }
    std::wcout << L"[+] Process found and accessible\n";
    CloseHandle(h1);
    return true;
}


bool ProcessManager::ChooseProcess(const std::vector<ProcessInfo>& processes, DWORD targetPID) {
    std::wcout << L"Enter Process PID: ";
    // Search the previously enumerated process list
    const ProcessInfo* selectedProcess = nullptr;
    for (const auto& p : processes) {
        if (p.processId == targetPID) {
            selectedProcess = &p;
            break;
        }
    }
    if (selectedProcess == nullptr) {
        std::wcout << L"[!] PID not found in the process list\n";
        return false;
    }
    // Verify that the process is still accessible
    if (!ValidateProcessById(targetPID)) {
        std::wcout << L"[!] Process may have exited or access was denied\n";
        return false;
    }
    // Display selected process information
    std::wcout << L"<----------------- SELECTED PROCESS ----------------->\n";
    std::wcout << L"[+] Process Name: " << selectedProcess->processName << std::endl;
    std::wcout << L"[+] Process PID: " << selectedProcess->processId << std::endl;
    std::wcout << L"[+] Process Parent PID: " << selectedProcess->parentProcessId << std::endl;
    std::wcout << L"[+] Process Thread Count: " << selectedProcess->threadCount << std::endl;
    std::wcout << L"<------------------ x ----------------->\n";
    return true;
}


void ProcessManager::DisplayProcesses(
    const std::vector<ProcessInfo>& processes
) {
    std::wcout << L"Total Running Processes: "
               << processes.size() << std::endl;

    std::wcout << L"<----------------- RUNNING PROCESSES ----------------->\n";

    std::wcout << std::left
               << std::setw(8) << L"INDEX"
               << std::setw(35) << L"PROCESS NAME"
               << std::setw(10) << L"PID"
               << std::endl;
    int index = 0;
    for (const auto& p : processes) {
        std::wcout << std::left
                   << std::setw(8) << index++
                   << std::setw(35) << p.processName
                   << std::setw(10) << p.processId
                   << std::endl;
    }
    std::wcout << L"<------------------ x ----------------->\n";
}


bool ProcessManager::EnumerateProcesses(std::vector<ProcessInfo>& processes) {
    processes.clear();
    HANDLE pS = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); // taking snapshot of all the processes running in the system
    if (pS == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        std::wcout << L"[!] Failed to take process snapshot\n";
        std::wcout << L"Error status code: " << error << std::endl;
        return false;
    }
    PROCESSENTRY32W pe32{};
    pe32.dwSize = sizeof(pe32);
    if (!Process32FirstW(pS, &pe32)) {
        DWORD error = GetLastError();
        CloseHandle(pS);
        if (error == ERROR_NO_MORE_FILES) {
            return true;
        }
        std::wcout << L"[!] Process32FirstW failed\n";
        std::wcout << L"Error status code: " << error << std::endl;
        return false;
    }
    do {
        ProcessInfo pInfo(
            pe32.th32ProcessID,
            pe32.szExeFile,
            pe32.th32ParentProcessID,
            pe32.cntThreads
        );
        processes.push_back(pInfo);
    } while (Process32NextW(pS, &pe32));
    DWORD error = GetLastError();
    CloseHandle(pS);
    if (error != ERROR_NO_MORE_FILES) {
        std::wcout << L"[!] Process enumeration stopped unexpectedly\n";
        std::wcout << L"Error status code: " << error << std::endl;
        processes.clear();
        return false;
    }
    return true;
}
