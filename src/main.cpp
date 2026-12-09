#include "process/ProcessManager.h"
#include "memory/MemoryInspector.h"


int wmain(){
    ProcessManager manager;
    std::vector<ProcessInfo> processes;
    if(!manager.EnumerateProcesses(processes)){
        std::wcout << "[!] process enumeration failed" << std::endl;
        return 1;
    }
    manager.DisplayProcesses(processes);
    DWORD targetPID;
    std::wcout << "enter process PID: ";
    std::cin >> targetPID;
    if(!manager.ChooseProcess(processes, targetPID)){
        std::wcout << "[!] failed to choose process" << std::endl;
        return 2;
    }
    MemoryInspector mem1;
    if(!mem1.VirtualAddrMapping(targetPID)){
        return 3;
    }
    return 0;
}