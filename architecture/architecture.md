## High Level Architecture

![High Level Architecture Diagram](./images/arch1.png)

## File and Folder Structure

- Below is the basic idea of how the file and folder structure might look like but changes can be made during the course of developement of the project.

```

CustomProcessInjector/
│
├── CMakeLists.txt
├── README.md
├── LICENSE
│
├── docs/
│   ├── architecture.md
│   ├── windows_internals.md
│   ├── api_hashing.md
│   ├── pe_format.md
│   └── development_log.md
│
├── include/
│   ├── core/
│   │   ├── Logger.hpp
│   │   ├── Error.hpp
│   │   └── Result.hpp
│   │
│   ├── hashing/
│   │   ├── HashAlgorithm.hpp
│   │   ├── ApiHash.hpp
│   │   └── HashResolver.hpp
│   │
│   ├── platform/
│   │   └── windows/
│   │       ├── WinHandle.hpp
│   │       ├── Process.hpp
│   │       ├── ProcessInfo.hpp
│   │       └── WinError.hpp
│   │
│   ├── pe/
│   │   ├── PEParser.hpp
│   │   ├── DOSHeader.hpp
│   │   ├── NTHeaders.hpp
│   │   └── ExportDirectory.hpp
│   │
│   ├── lab/
│   │   ├── LabController.hpp
│   │   ├── PayloadSimulator.hpp
│   │   └── LabResult.hpp
│   │
│   └── app/
│       ├── CommandLine.hpp
│       └── Application.hpp
│
├── src/
│   ├── main.cpp
│   │
│   ├── core/
│   │   ├── Logger.cpp
│   │   └── Error.cpp
│   │
│   ├── hashing/
│   │   ├── ApiHash.cpp
│   │   └── HashResolver.cpp
│   │
│   ├── platform/
│   │   └── windows/
│   │       ├── Process.cpp
│   │       ├── ProcessInfo.cpp
│   │       └── WinError.cpp
│   │
│   ├── pe/
│   │   └── PEParser.cpp
│   │
│   ├── lab/
│   │   ├── LabController.cpp
│   │   └── PayloadSimulator.cpp
│   │
│   └── app/
│       ├── CommandLine.cpp
│       └── Application.cpp
│
├── tests/
│   ├── hashing/
│   │   └── HashTests.cpp
│   ├── pe/
│   │   └── PEParserTests.cpp
│   ├── process/
│   │   └── ProcessTests.cpp
│   └── lab/
│       └── LabTests.cpp
│
├── samples/
│   ├── child_process/
│   └── test_pe/
│
└── build/
```

