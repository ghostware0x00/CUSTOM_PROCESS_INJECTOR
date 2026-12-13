#pragma once
#include <iostream>

extern "C" __declspec(dllexport) void hello();
extern "C" __declspec(dllexport) void startShell();
extern "C" __declspec(dllexport) bool initializePayload();
extern "C" __declspec(dllexport) bool isPayloadInitialized();
extern "C" __declspec(dllexport) void shutDownPayload();


/*

create a process and launch the shell code

*/