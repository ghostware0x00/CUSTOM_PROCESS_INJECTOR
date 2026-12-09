#pragma once
#include <Windows.h>
#include <iostream>
#include <string> // for std::to_wstring
#include <iomanip> // used for formatting the display text
#include <cstdint> // used for uintptr_t

class MemoryInspector{
    public:
        int targetPID;
        bool VirtualAddrMapping(DWORD targetPID);
        std::wstring StateToString(DWORD state);
        std::wstring TypeToString(DWORD type);
        std::wstring ProtectToString(DWORD protect);
};