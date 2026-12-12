#include "process/ProcessManager.h"
#include "memory/MemoryInspector.h"
#include "cli/menu.h"


void Menu::cli(){
    std::wcout << L"---------------------------------" << std::endl;
    std::wcout << L"|0. Exit                         |" << std::endl;
    std::wcout << L"|1. list all processes           |" << std::endl;
    std::wcout << L"|2. memory inspect by PID        |" << std::endl;
    std::wcout << L"|4. process injection            |" << std::endl;
    std::wcout << L"---------------------------------" << std::endl;
}


int wmain(){
    // ProcessManager manager;
    // std::vector<ProcessInfo> processes;
    // if(!manager.EnumerateProcesses(processes)){
    //     std::wcout << "[!] process enumeration failed" << std::endl;
    //     return 1;
    // }
    ProcessManager manager;
    std::vector<ProcessInfo> processes;
    int choice;
    char retry = '\0';
    while(true){
        Menu::cli();
        std::cout << "Enter your choice: ";
        switch(choice){
            case 0:{
                std::wcout << L"[-] exiting program" << std::endl;
                exit(0);
            }
            case 1:{
                while(true){
                    std::wcout << L"Do you want to list all currently running processes(Y/N)? ";
                    std::cin >> retry;
                    if(retry != 'Y')
                        break;
                    if(!manager.EnumerateProcesses(processes)){
                        std::wcout << "[!] process enumeration failed" << std::endl;
                        break;
                    }
                    manager.DisplayProcesses(processes);
                }
            }
            case 2:{
                if(processes.empty()){
                    std::cout << "[!] you need to list all the currently running processes first" << std::endl;
                    break;
                }
                DWORD targetPID;
                std::wcout << L"Enter Process PID: ";
                std::cin >> targetPID;
                if(!manager.ChooseProcess(processes, targetPID)){
                    std::wcout << "[!] failed to choose process" << std::endl;
                    break;
                }
                break;
            }
            case 3:{
                break;
            }
            case 4:{
                break;
            }
            default:
                std::cout << "[!] INVALID CHOICE" << std::endl;
        }
        
    }
    // manager.DisplayProcesses(processes);
    // DWORD targetPID;
    // std::wcout << "enter process PID: ";
    // std::cin >> targetPID;
    // if(!manager.ChooseProcess(processes, targetPID)){
    //     std::wcout << "[!] failed to choose process" << std::endl;
    //     return 2;
    // }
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