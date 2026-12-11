cl /EHsc /std:c++17 /Isrc src\main.cpp src\process\ProcessManager.cpp src\memory\MemoryInspector.cpp src\memory\MemoryRegion.cpp /Fe:Injector.exe

cl /LD /EHsc src\payload_dll\Payload.cpp src\payload_dll\Payload.h /Fe:src\payload_dll\Payload.dll /Fo:src\payload_dll\Payload.obj