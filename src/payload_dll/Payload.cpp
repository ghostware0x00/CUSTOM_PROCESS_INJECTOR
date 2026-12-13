#include "Payload.h"
#include <Windows.h>

extern "C" __declspec(dllexport) void hello(){
    std::wcout << L"[+] my custom dll code for testing purposes" << std::endl;
}

extern "C" __declspec(dllexport) void startShell(){
    STARTUPINFOW startupInfo = {0};
    startupInfo.cb = sizeof(startupInfo);
    startupInfo.dwFlags = STARTF_USESHOWWINDOW;
    startupInfo.wShowWindow = SW_SHOW;

    PROCESS_INFORMATION processInfo = {0};

    wchar_t cmdPath[MAX_PATH] = {0};
    DWORD pathLength = GetEnvironmentVariableW(L"ComSpec", cmdPath, MAX_PATH);
    if (pathLength == 0 || pathLength >= MAX_PATH) {
        wchar_t systemDirectory[MAX_PATH] = {0};
        UINT directoryLength = GetSystemDirectoryW(systemDirectory, MAX_PATH);
        if (directoryLength == 0 || directoryLength >= MAX_PATH) {
            std::wcout << L"[!] failed to locate the Windows system directory" << std::endl;
            std::wcout << L"Error status code: " << GetLastError() << std::endl;
            return;
        }

        swprintf_s(cmdPath, MAX_PATH, L"%s\\cmd.exe", systemDirectory);
    }

    if (!CreateProcessW(
            cmdPath,
            NULL,
            NULL,
            NULL,
            FALSE,
            CREATE_NEW_CONSOLE,
            NULL,
            NULL,
            &startupInfo,
            &processInfo)) {
        DWORD error = GetLastError();
        std::wcout << L"[!] failed to start cmd.exe process" << std::endl;
        std::wcout << L"Error status code: " << error << std::endl;
        return;
    }

    CloseHandle(processInfo.hProcess);
    CloseHandle(processInfo.hThread);
}



/*

our payload code is present in payload.cpp
we need to compile this source code to form a .dll file
also we need to make sure the functions are exported using __declspec(dllexport) because dll functions are private by default 
by exporting them, we are making sure other .cpp files like main.cpp can use them by loading the .dll using LoadLibraryW()
now why we use extern "C" ... thats because without it C++ scrambles the name of each function inside the .dll to something gibberish 
so when we load the payload.dll and then call the function we will mess up the name because of this scrambling
after we find the correct name, we use GetProcAddress() to get the address of the exported function and then use that address variable to call the particular dll function we want to execute

*/