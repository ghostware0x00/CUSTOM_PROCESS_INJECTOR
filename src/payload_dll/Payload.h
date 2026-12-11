#pragma once
#include <iostream>

extern "C" __declspec(dllexport) bool initializePayload();
extern "C" __declspec(dllexport) bool isPayloadInitialized();
extern "C" __declspec(dllexport) void shutDownPayload();


