<div align = "center">

  <img src = "assets/termiflow_logo.png" alt = "TermiFlow logo">

  <a href = "LICENSE.md"><img src = "https://img.shields.io/github/license/tecnolgd/TermiFlow?color=1a1a1a&style=flat-square" alt = "License(MIT)"></a>
  <a href = "https://github.com/tecnolgd/TermiFlow/issues"><img src = "https://img.shields.io/badge/issues-open-1a1a1a?style=flat-square"></a>
  <a href="https://github.com/tecnolgd/TermiFlow/releases"><img src="https://img.shields.io/github/v/release/tecnolgd/TermiFlow?include_prereleases&color=1a1a1a&style=flat-square" alt="Release">
  </a>
  <a href="https://github.com/tecnolgd/TermiFlow/graphs/contributors"><img src="https://img.shields.io/github/contributors/tecnolgd/TermiFlow?color=1a1a1a&style=flat-square" alt="Contributors Badge">
  </a>
  <a href = "https://github.com/tecnolgd/TermiFlow/actions/workflows/termiflow_ci.yml"><img src = "https://img.shields.io/github/actions/workflow/status/tecnolgd/TermiFlow/termiflow_ci.yml?branch=main&color=1a1a1a&style=flat-square" alt="Build">
  </a>

</div>

<p align = "center">TermiFlow is a command-driven terminal tool that lets users launch applications, execute shortcuts, track command history, and much more — all from a single, fast, keyboard-centric interface.
</p>
<hr>

<div align = "center">

  <a href = "#quick-run">Quick Run</a> •
  <a href = "#feature-overview"> Feature Overview</a> •
  <a href = "#documentation"> Documentation</a> •
  <a href = "#support-this-project"> Support this project</a>
  
</div>


> [!NOTE]   
> Check out the [next stage CLI discussion(#109)](https://github.com/tecnolgd/TermiFlow/discussions/109) for details on TermiFlow's upcoming direction and to share feedback.


## Sample Menu

```txt
        --- TermiFlow (beta) ---
1. Launch an application
2. Manage shortcuts
3. View running tasks (unavailable)
4. Change theme
5. Config settings (unavailable)
6. Check History
7. View system stats
8. Session manager (unavailable)
9. Command Handler
0. Exit
Enter your choice:
```


## Why TermiFlow?

Modern systems are powerful but fragmented.  
TermiFlow exists to answer one question:      
*“Why should I leave the terminal to do simple things?”*

It’s designed for:
- developers
- power users
- anyone who prefers speed over clicks

## Quick Run

### Prerequisites
- Linux/Windows OS with g++ (used version 13.0.0) compiler (with MinGW for Windows cross-compilation)
- Basic terminal/command-line knowledge
- `make` utility installed

### Build Instructions
```bash
git clone https://github.com/tecnolgd/TermiFlow.git
```
```bash
cd TermiFlow
```

- **Using Makefile** (Recommended)

  - **On Linux:**
    ```bash
    make build        # or simply: make
    make run          # Build and run immediately
    make rebuild      # Clean and rebuild
    ```

  - **On Windows (requires MinGW):**
    ```bash
    mkdir build
    make windows
    ```

  - **Other useful targets:**
    ```bash
    make help         # Show all available targets
    make clean        # Remove build artifacts
    make info         # Display build information
    ```

-  **Manual Build** (Without Makefile)

  - **On Linux:**
    ```bash
    g++ src/main.cpp src/core/*.cpp src/features/*.cpp -o termiflow -I./include
    ```

  - **On Windows (MinGW):**
    ```bash
    x86_64-w64-mingw32-g++ src/main.cpp src/core/*.cpp src/features/*.cpp -o termiflow.exe -I./include -static -static-libgcc -static-libstdc++
    ```

### Running the application

After building, run the application:

```bash
./build/termiflow    # on Linux
```
```bash
./build/termiflow.exe   # on Windows
```

## Feature Overview

| Feature | Description | Status |
|---------|-------------|--------|
| **Command Handler** | Central command parser and dispatcher | ✓ Implemented |
| **Application Launcher** | Launch system applications directly | ✓ Implemented |
| **Custom Shortcuts** | Define your own app launch shortcuts | ✓ Implemented (Currently for Windows apps) |
| **Theme Manager** | Light/Dark themes and optional built-in presets | ✓ Implemented |
| **Command History** | Display previous commands | ✓ Implemented |
| **System Stats** | Display CPU, Memory, Uptime info | ✓ Implemented (Windows & linux) |
| **Configuration** | Auto-launch previously used theme as default theme | ✓ Implemented |


## Features Implemented (Current)         

-  **Command Handler**       
    - Central command parser and dispatcher        
    - Routes user input to appropriate modules
    - Neatly handles unknown commands

- **Application Launcher**		
	- Launches system applications **directly** from the terminal
	- **Platform-aware** execution logic (Windows/Linux)

- **Custom Shortcuts**
	- Users can define their **own** shortcuts  
  	Example:
  	```bash
  	shortcuts add  chrome c
  	```

> [!NOTE]      
> Shortcuts are currently defined for Windows systems; Linux support comming soon!


- **Terminal theme management**
	- Provides *light* and *dark* themes plus optional built-in presets
	- Enable, disable, list, and switch themes from the theme menu

- **Command history** 
	- Stores every command typed in command-line mode.
	- Displays commands up to the most recent command.

- **System stats view**
	- Displays system stats like **CPU usage(N/A)**, **Memory usage** and **Uptime**    
  - Currently works for windows systems.

## Architecture & Design

### Overview

```mermaid
flowchart LR
    main["main.cpp"] --> app["ApplicationService"]
    app --> ui["UIService"]
    app --> cfg["ConfigService"]
    app --> feat["Feature modules<br/>launch, shortcuts, history,<br/>system stats, theme"]
    app --> cmd["Command handler"]
    cmd --> feat
    cfg --> conf[("config/termiflow.conf")]
```

For the full system diagram, the three build entry points and the menu and command flows, see [Architecture](assets/docs/architecture.md#system-architecture).

### Separation of Concerns

TermiFlow follows **clean architecture** principles with clear separation between:

- **Business Logic Layer**
	- **ApplicationService** - Core orchestration and business rules
	- **CommandHandler** - Command parsing and routing
	- Feature modules (Launch, History, Shortcuts, etc.)

- **UI Service Layer**
	- **UIService** - Centralized user interface and output handling
	- Handles all user prompts, messages, and display formatting
	- Isolated from business logic

- **Data/Configuration Layer**
	- **ConfigService** - Configuration file I/O and management
	- **Persistence** - History and settings storage
	- File operations decoupled from business logic

### Working

- TermiFlow is built around a **modular C++** core with **clean separation of concerns**.    
- Each feature (launching, shortcuts, history, etc.) is implemented as a separate module, making it easy to extend and maintain.    
- The command handler parses user input and dispatches it to the appropriate module.
- UI interactions are handled by `UIService`, keeping the business logic pure and testable.
- Configuration and persistence are managed through `ConfigService`, keeping file I/O isolated.

## Troubleshooting

1. **Application won't start:**
	- Ensure all dependencies (g++ compiler) are installed.
	- Check file permissions: `chmod +x ./build/main`.
	- Verify the build was successful.

2. **Shortcuts not working:**
	- Verify shortcuts were saved correctly with `shortcuts list`.
	- Re-add shortcuts if needed: `shortcuts add [app] [shortcut]`.

3. **System stats display:**
	- Currently optimized for Windows systems with slight linux support(unstable).
	- Cross-platform support coming soon.

## Documentation

- [**Architecture**](assets/docs/architecture.md)
- [**Commands Reference**](assets/docs/command_reference.md)
- [**Testing**](assets/docs/testing.md)
- [**Benchmarking**](assets/docs/benchmarking.md)
- [**Configuration**](assets/docs/config.md)
- [**Roadmap**](assets/docs/roadmap.md)

> For more details, refer to:
> - **Code comments** in source files for implementation details
> - **Header files** in `include/` directory for function details

## Contributors
A huge thanks to the developers contributing to TermiFlow.

- [@iamkyrin](https://github.com/iamkyrin)
- [@tanayqq](https://github.com/tanayqq)
- [@Adhirajsingh2507](https://github.com/Adhirajsingh2507)
- [@lesbass](https://github.com/lesbass)
- [@DanielGavzeMoav-AI](https://github.com/DanielGavzeMoav-AI)
- [@vovosta](https://github.com/vovosta)
- [@AnushreeKasturi](https://github.com/AnushreeKasturi)
- [@ayushg-1506](https://github.com/ayushg-1506)
- [@KhoroshenkoDmitry](https://github.com/KhoroshenkoDmitry)
- [@Aatish-hari](https://github.com/Aatish-hari)

## Support This Project

If TermiFlow has positively impacted your workflow, consider:
- Starring this repository
- Forking the project
- Sharing feedback and suggestions
- [Contributing](CONTRIBUTING.md) to the codebase

## License
MIT
