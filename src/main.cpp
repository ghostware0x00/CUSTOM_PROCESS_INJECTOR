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
    // testing custom dll loading
    HMODULE payloadDll = LoadLibraryW(L"src\\payload_dll\\Payload.dll");
    if(payloadDll == nullptr){
        std::wcout << "[!] payload.dll loading failed" << std::endl;
        return 4;
    }
    std::wcout << "[+] payload.dll loading was sucessfull" << std::endl;
    FreeLibrary(payloadDll);
    // GetProcAddress(payloadDll, "hello"); // this function name has to be in ANSII 
    // void(*hello)() = reinterpret_cast<void(*)()>(GetProcAddress(payloadDll, "hello"));
    // // we are creating a function pointer so void(*) and the () is the parameter braces and this void hello() doesnt have any
    // // void function pointer so void(*hello)(). we cannot directly call the function so using pointer to call it
    // hello();
    return 0;
}