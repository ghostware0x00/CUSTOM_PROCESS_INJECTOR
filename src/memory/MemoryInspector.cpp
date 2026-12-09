#include <memory/MemoryInspector.h>
#include <memory/MemoryRegion.h>

bool MemoryInspector::VirtualAddrMapping(DWORD targetPID){
    std::wcout << L"[*] performing process memory inspection" << std::endl;
    HANDLE h1 = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, targetPID);
    if(h1 == nullptr){
        std::wcout << GetLastError() << std::endl;
        return false;
    }
    bool flag = false;
    DWORD processSize = MAX_PATH;
    wchar_t pNameBuff[MAX_PATH];
    std::wstring processFullPath = L"";
    if(QueryFullProcessImageNameW(h1, 0, pNameBuff, &processSize)){
        processFullPath = pNameBuff; // getting the absolute path of the process
    }
    SIZE_T totalRegions = 0;
    SIZE_T committedMemory = 0;
    SIZE_T reservedMemory = 0;
    uintptr_t address = 0; // unsigned integer in c/c++ guranteed to be large enough to store
    MEMORY_BASIC_INFORMATION mbi = {0};
    std::wcout << L"<------------------------------ PROCESS MEMORY INSPECTION ------------------------------->" << std::endl;
    std::wcout << std::wstring(120, L'-') << std::endl;
    std::wcout << std::left
            << std::setw(20) << L"BASE ADDRESS"
            << std::setw(20) << L"ALLOCATION BASE"
            << std::setw(15) << L"SIZE"
            << std::setw(15) << L"STATE"
            << std::setw(25) << L"PROTECTION"
            << std::setw(15) << L"TYPE"
            << std::endl;
    std::wcout << std::wstring(110, L'-') << std::endl;
    std::wcout << L"------------------------------------------------------------------------------------------" << std::endl;
    while(true){
        SIZE_T vQuery = VirtualQueryEx(h1, reinterpret_cast<LPVOID>(address), &mbi, sizeof(mbi));
        if(vQuery == sizeof(mbi)){
            totalRegions++;
            if(mbi.State == MEM_COMMIT)
                committedMemory += mbi.RegionSize;
            else if(mbi.State == MEM_RESERVE)
                reservedMemory += mbi.RegionSize;
            MemoryRegion region(mbi);
            region.Display();
            uintptr_t regionBase = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
            uintptr_t regionSizeValue = static_cast<uintptr_t>(mbi.RegionSize);
            if(regionSizeValue > UINTPTR_MAX - regionBase) // address overflow condition checking
                break;
            uintptr_t nextAddress = regionBase + regionSizeValue;
            if(nextAddress <= address)
                break;
            address = nextAddress;
        }
        else{
            DWORD errCode = GetLastError();
            if(errCode == ERROR_INVALID_PARAMETER){  // reached the end of the process address space
                flag = true;
                break;
            }
            std::wcout << L"[!] virtual address mapping failed" << std::endl;
            std::wcout << L"Error status code: " << errCode << std::endl;
            CloseHandle(h1);
            return false;
        }
    }
    CloseHandle(h1);
    std::wcout << L"------------------------------------------------------------------------------------------" << std::endl;
    std::wcout << L"[+] Total Regions: " << totalRegions << std::endl;
    std::wcout << L"[+] Committed Memory: " << (committedMemory / 1024) << L" KB" << std::endl;
    std::wcout << L"[+] Reserved Memory: " << (reservedMemory / 1024) << L" KB" << std::endl;
    std::wcout << L"[+] process memory inspection completed" << std::endl;
    return true;
}