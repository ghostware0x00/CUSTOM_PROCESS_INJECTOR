## DEVELOP PHASE 3 DEVELOPMENT

## WHAT TO STUDY

Study:
- What DllMain is.
- The DLL_PROCESS_ATTACH event.
- The DLL_PROCESS_DETACH event.
- The DLL_THREAD_ATTACH and DLL_THREAD_DETACH events.
- The HINSTANCE parameter.
- The LPVOID reserved parameter.
- Why DllMain should perform minimal work.
- Loader lock and why complex initialization inside DllMain is dangerous.

Function Template
```cpp
BOOL WINAPI DllMain(
    HINSTANCE hinstDLL,
    DWORD fdwReason,
    LPVOID lpvReserved
);
```

## WHAT TO DELIVER BY THE END OF PHASE 3

- Detect DLL load.
- Detect DLL unload.
- Record the lifecycle event.
- Avoid heavy initialization in the entry point.
- Keep entry-point logic minimal.

