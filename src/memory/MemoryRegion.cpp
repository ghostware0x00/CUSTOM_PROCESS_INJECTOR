#include <memory/MemoryRegion.h>


std::wstring MemoryRegion::StateToString()const{
    switch(state){
        case MEM_COMMIT: return L"COMMIT";
        case MEM_RESERVE: return L"RESERVE";
        case MEM_FREE: return L"FREE";
        default: return L"UNKNOWN";
    }
}

std::wstring MemoryRegion::TypeToString()const{
    switch(type){
        case MEM_PRIVATE: return L"PRIVATE";
        case MEM_MAPPED: return L"MAPPED";
        case MEM_IMAGE: return L"IMAGE";
        default: return L"---";
    }
}


std::wstring MemoryRegion::ProtectToString()const{
    if(protect == 0) return L"---";
    DWORD baseProtect = protect & 0xFF; // strip modifier flags like PAGE_GUARD to read base protection4
    std::wstring result;
    switch(baseProtect){
        case PAGE_NOACCESS: 
            result =  L"NOACCESS";
            break;
        case PAGE_READONLY: 
            result = L"READONLY";
            break;
        case PAGE_READWRITE: 
            result =  L"READWRITE"; 
            break;
        case PAGE_WRITECOPY: 
            result = L"WRITECOPY";
            break;
        case PAGE_EXECUTE: 
            result = L"EXECUTE";
            break;
        case PAGE_EXECUTE_READ:
            result = L"EXECUTE_READ";
            break;
        case PAGE_EXECUTE_READWRITE:
            result = L"EXECUTE_READWRITE";
            break;
        case PAGE_EXECUTE_WRITECOPY:
            result = L"EXECUTE_WRITECOPY";
            break;
        default: return L"OTHER";
    }
    if(protect & PAGE_GUARD)
        result += L" | GUARD";
    if(protect & PAGE_NOCACHE)
        result += L" | NOCACHE";
    if(protect & PAGE_WRITECOMBINE)
        result += L" | WRITECOMBINE";
    return result;    
}


void MemoryRegion::Display()const{
    std::wcout << std::left
               << L"0x" << std::right << std::hex
               << std::setw(16) << std::setfill(L'0') << baseAddress
               << L"  0x"
               << std::setw(16) << allocationBase
               << std::dec << std::setfill(L' ')
               << L"  "
               << std::left
               << std::setw(15) << (std::to_wstring(regionSize / 1024) + L" KB")
               << std::setw(15) << StateToString()
               << std::setw(25) << ProtectToString()
               << std::setw(15) << TypeToString()
               << std::endl;
}