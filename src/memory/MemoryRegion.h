#pragma once
#include <Windows.h>
#include <iostream>
#include <iomanip>
#include <cstdint>
#include <string>

class MemoryRegion{
    private:
        // baseaddress is the starting address of the specific sub memory region
        // allocation base is the starting address of the entire memory region
        uintptr_t baseAddress, allocationBase;
        SIZE_T regionSize;
        DWORD state, protect, type;
    public:
        MemoryRegion(const MEMORY_BASIC_INFORMATION &mbi)
            : baseAddress(reinterpret_cast<uintptr_t>(mbi.BaseAddress)),
              allocationBase(reinterpret_cast<uintptr_t>(mbi.AllocationBase)),
              regionSize(mbi.RegionSize),
              state(mbi.State),
              protect(mbi.Protect),
              type(mbi.Type){}

        std::wstring StateToString() const;
        std::wstring ProtectToString() const;
        std::wstring TypeToString() const;
        void Display() const;
};