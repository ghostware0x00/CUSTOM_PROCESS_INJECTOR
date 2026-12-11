#include "payload_dll/Payload.h"

extern "C" __declspec(dllexport) void hello(){
    std::wcout << L"[+] my custom dll code for testing purposes" << std::endl;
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