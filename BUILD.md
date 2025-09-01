# Build & Run Instructions — Cvas Engine

This document describes how to build and run the CVAS Engine demo project.

---

## Requirements
- **Compiler:**  
  - MSVC (recommended)  
- **SDKs:**  
  - Windows 10 SDK
  - DirectX 12 runtime (included in Windows 10+)  

No external libraries are required, this project is designed to avoid third-party libraries and even standard C runtime (`libc`).

---

## Build

**Building just the engine**

   ```cmd
   git clone https://github.com/kosper/cvas_engine.git
   cd cvas_engine
   cd build
   build.bat
  ```

**Building and running the Demo project**

  ```cmd
   git clone https://github.com/kosper/cvas_engine.git
   cd cvas_engine
   cd demo
   build_all_run.bat
  ```

**Building and running a release build**

  ```cmd
   git clone https://github.com/kosper/cvas_engine.git
   cd cvas_engine
   cd demo
   build_all_run.bat release
  ```
