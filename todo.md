## WHAT TO DELIVER (CHECKLIST)

Your Phase 2 should produce a working memory inspection utility for a controlled target process.
Functional requirements
- [DONE] Select a target process using your Phase 1 implementation.
- [DONE] Validate the target PID.
- [ ] Obtain a process handle with appropriate query permissions.
- [ ] Enumerate the target's virtual memory regions.
- [ ] Collect the region base address.
- [ ] Collect the region size.
- [ ] Collect the allocation base.
- [ ] Collect the memory state.
- [ ] Collect the memory protection.
- [ ] Collect the allocation protection.
- [ ] Collect the memory type.
- [ ] Display all collected regions in a readable table.
- [ ] Display a total region count.
- [ ] Calculate a summary of committed and reserved memory.
- [ ] Handle API failures and invalid handles.
- [ ] Close the process handle properly.
- [ ] Handle target termination or changes during inspection.

## VISUAL LOOK OF WHAT PHASE 2 WILL LOOK LIKE AFTER COMPLETION

```powershell
============================================================
              PROCESS MEMORY INSPECTOR
============================================================

Target Process : TargetHost.exe
Target PID     : 4820
Architecture   : x64

------------------------------------------------------------
BASE ADDRESS     SIZE       STATE      PROTECTION    TYPE
------------------------------------------------------------
0x00010000       4 KB       FREE       ---           ---
0x00020000       64 KB      RESERVE    ---           PRIVATE
0x00030000       16 KB      COMMIT     READWRITE     PRIVATE
0x00040000       32 KB      COMMIT     READONLY      IMAGE
0x00050000       8 KB       COMMIT     EXECUTE_READ  IMAGE
------------------------------------------------------------

Total Regions      : 5
Committed Memory   : 56 KB
Reserved Memory    : 64 KB

============================================================
         MEMORY INSPECTION COMPLETED
============================================================
```

## WHAT TO DO

Phase 2 — Process memory inspection
Windows Internals
Folder: src/memory/
Implement
- Memory region enumeration.
- Memory region information display.
- Region protection inspection.
- Region type inspection.
- Memory layout reporting for your controlled target.

## WHAT TO UNDERSTAND BEFORE CODING

```
Phase 2 — OS Concepts & Win32 API Study Checklist
Study these concepts briefly before coding src/memory/.
Windows Internals Checklist
✓	OS Concept	Windows API / Structure
☐	Process virtual address space	VirtualQueryEx()
☐	Virtual vs physical addresses	MEMORY_BASIC_INFORMATION
☐	Memory pages and page size	GetSystemInfo()
☐	Address-space boundaries	SYSTEM_INFO
☐	Memory regions and region layout	VirtualQueryEx()
☐	Reserved, committed, and free memory	MEM_COMMIT, MEM_RESERVE, MEM_FREE
☐	Page protection and access permissions	PAGE_READONLY, PAGE_READWRITE, PAGE_EXECUTE_READ, etc.
☐	Memory protection modifiers	PAGE_GUARD, PAGE_NOCACHE
☐	Private, mapped, and image memory	MEM_PRIVATE, MEM_MAPPED, MEM_IMAGE
☐	Region base vs allocation base	MEMORY_BASIC_INFORMATION
☐	Memory size and address representation	SIZE_T, uintptr_t
☐	32-bit vs 64-bit address spaces	SYSTEM_INFO, IsWow64Process2()
☐	Process handles and access rights	OpenProcess(), CloseHandle()
☐	API failure and error handling	GetLastError(), VirtualQueryEx() return value

Win32 APIs — Practical Study
API	What you need to understand
OpenProcess()	Opening a target process with query access
VirtualQueryEx()	Querying successive virtual memory regions
GetSystemInfo()	Obtaining page size and address-space limits
CloseHandle()	Releasing the process handle
GetLastError()	Handling API failures
IsWow64Process2()	Understanding target process architecture

Before Coding, You Should Understand
- [ ] What a virtual address space is.
- [ ] How memory is divided into pages and regions.
- [ ] Difference between reserved, committed, and free memory.
- [ ] Difference between memory protection and memory type.
- [ ] How VirtualQueryEx() traverses the address space.
- [ ] How to interpret MEMORY_BASIC_INFORMATION.
- [ ] How to safely represent addresses and region sizes.
- [ ] Why memory regions may change during inspection.
```


```bash
4. What you still need to implement or fix
Remaining work
1. Fix process access rights
- Review the access mask passed to OpenProcess().
- VirtualQueryEx() requires PROCESS_QUERY_INFORMATION according to its documented access requirements.
- Your current use of PROCESS_QUERY_LIMITED_INFORMATION should be changed for this inspection flow.
2. Fix remote address traversal
- You currently start scanning with a pointer-like value and advance it using address + mbi.RegionSize.
- A remote process address should be treated as an address value, not as a normal pointer to your own memory.
- Use an address representation such as uintptr_t and check for overflow before advancing.
3. Handle FREE region protection correctly
- For MEM_FREE, protection fields aren't meaningful in the same way as committed memory.
- Display --- rather than interpreting a protection value as if the region were an active allocation.
4. Improve the scan termination logic
- Replace the flag approach with a clear enumeration result.
- Distinguish:
  - Successful scan completion
  - VirtualQueryEx() failure
  - Invalid or inaccessible process
  - Process termination during scanning
5. Add proper handle cleanup
- Ensure CloseHandle() is called on every exit path after a successful OpenProcess().
- Avoid leaving the handle open if an API call fails.
6. Improve error reporting
- Capture and report GetLastError() when relevant APIs fail.
- Avoid treating an API failure as a normal scan completion.
7. Improve address and size formatting
- Display addresses in fixed-width hexadecimal format appropriate for the architecture.
- Display region sizes in KB or MB in a consistent way.
- Consider retaining the original byte size for calculations rather than relying on rounded display values.
8. Display AllocationBase
- You currently report the region base address.
- Add AllocationBase to the report so you can understand which regions belong to the same original allocation.
9. Improve protection parsing
- Handle protection modifiers such as PAGE_GUARD and PAGE_NOCACHE.
- Separate the base protection from additional flags when displaying the result.
- Don't assume every protection value corresponds to one simple PAGE_* constant.
10. Remove unused variables
- Review the memory inspection implementation and remove variables that aren't needed.
- If you retrieve the image path, either display/use it or remove the unnecessary query.
11. Add system architecture/page information
- Use GetSystemInfo() to display system page size and address-related information.
- This will help connect the memory-region report to the OS concepts you're studying.
12. Test more than just your Injector process
- Test your own Injector.exe.
- Test your controlled TargetHost.exe.
- Test a process with different memory allocations.
- Test an invalid PID.
- Test what happens if the target exits during enumeration.
- Compare the report across multiple runs.
```


## ADD THIS CODE TO PROJECT

```cpp

if (vQuery == sizeof(mbi))
{
    totalRegions++;

    if (mbi.State == MEM_COMMIT)
        committedMemory += mbi.RegionSize;
    else if (mbi.State == MEM_RESERVE)
        reservedMemory += mbi.RegionSize;

    MemoryRegion region(mbi);
    region.Display();

    uintptr_t regionBase =
        reinterpret_cast<uintptr_t>(mbi.BaseAddress);

    uintptr_t regionSizeValue =
        static_cast<uintptr_t>(mbi.RegionSize);

    if (regionSizeValue > UINTPTR_MAX - regionBase)
        break;

    uintptr_t nextAddress = regionBase + regionSizeValue;

    if (nextAddress <= address)
        break;

    address = nextAddress;
}
```