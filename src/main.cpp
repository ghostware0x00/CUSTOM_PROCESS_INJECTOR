#include "process/ProcessManager.h"
#include "memory/MemoryInspector.h"
#include "cli/menu.h"


int wmain(){
    ProcessManager manager;
    std::vector<ProcessInfo> processes;
    int choice = 0;
    while(true){
        Menu::cli();
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        switch(choice){
            case 0:{
                std::wcout << L"[-] exiting program" << std::endl;
                exit(0);
            }
            case 1:{
                if (!manager.EnumerateProcesses(processes)){
                    std::wcout << L"[!] Process enumeration failed\n";
                    break;
                }
                manager.DisplayProcesses(processes);
                break;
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
                MemoryInspector mem1;
                if(!mem1.VirtualAddrMapping(targetPID))
                    break;
                std::wcout << L"[+] process virtual address space inspection completed" << std::endl;
                break;
            }
            case 3:{
                // testing custom dll loading
                HMODULE payloadDll = LoadLibraryW(L"Payload.dll");
                if(payloadDll == nullptr){
                    std::wcout << "[!] payload.dll loading failed" << std::endl;
                    return 4;
                }
                std::wcout << "[+] payload.dll loading was sucessfull" << std::endl;
                std::wcout << "[*] calling the command prompt(cmd.exe) ..." << std::endl;
                FARPROC funcAddr = GetProcAddress(payloadDll, "startShell");
                if(funcAddr == nullptr){
                    std::wcout << L"[!] failed to call command prompt" << std::endl;
                    FreeLibrary(payloadDll);
                    break;
                }
                void(*startShell)() = reinterpret_cast<void(*)()>(funcAddr);
                startShell();
                break;
            }
            default:
                std::cout << "[!] INVALID CHOICE" << std::endl;
        }
    }
    // GetProcAddress(payloadDll, "hello"); // this function name has to be in ANSII 
    // void(*hello)() = reinterpret_cast<void(*)()>(GetProcAddress(payloadDll, "hello"));
    // // we are creating a function pointer so void(*) and the () is the parameter braces and this void hello() doesnt have any
    // // void function pointer so void(*hello)(). we cannot directly call the function so using pointer to call it
    // hello();
    return 0;
}