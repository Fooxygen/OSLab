<a id="readme-top"></a>

English |
[简体中文](./README.md)

<div align="center">

<pre>
 ██████╗ ███████╗██╗      █████╗ ██████╗ 
██╔═══██╗██╔════╝██║     ██╔══██╗██╔══██╗
██║   ██║███████╗██║     ███████║██████╔╝
██║   ██║╚════██║██║     ██╔══██║██╔══██╗
╚██████╔╝███████║███████╗██║  ██║██████╔╝
 ╚═════╝ ╚══════╝╚══════╝╚═╝  ╚═╝╚═════╝ 
</pre>

  <h3 align="center">OSLab</h3>
  <p align="center">
    The Course Project for Operating Systems, Tianjin University of Technology
  </p>

</div>

## About the Repository

OSLab is the laboratory repository for the Operating Systems course at **the School of Computer Science and Engineering, Tianjin University of Technology**.

OSLab uses C++ to simulate **processor scheduling, memory allocation and reclamation, and disk scheduling algorithms** in operating systems. The repository mainly contains the implementations of these course experiments. Currently completed:

- Experiment 1: processor scheduling algorithm simulation (dynamic priority algorithm);
- Experiment 2: memory allocation and reclamation algorithm simulation (FF, BF, WF);
- Experiment 3: disk scheduling algorithm simulation (FCFS, SSTF, SCAN, CSCAN, NStepSCAN).

To build and run the program, refer to **Build & Run** below.

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>

## Structure

| Directory | Task |
| - | - |
| `src/common/` | Random utilities |
| `src/tui/` | Terminal control, color highlighting, key input, and main menu |
| `src/lab1/defs/` | Experiment 1: data structures and default parameters |
| `src/lab1/scheduler/` | Experiment 1: implementation of dynamic priority scheduling algorithm |
| `src/lab1/view/` | Experiment 1: pages and step-by-step playback display |
| `src/lab2/defs/` | Experiment 2: data structures and default parameters |
| `src/lab2/allocator/` | Experiment 2: implementation of FF, BF, and WF allocation and reclamation |
| `src/lab2/view/` | Experiment 2: pages and partition bar display |
| `src/lab3/defs/` | Experiment 3: data structures and default parameters |
| `src/lab3/scheduler/` | Experiment 3: implementation of five disk scheduling algorithms |
| `src/lab3/view/` | Experiment 3: pages and playback display |

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>

## Build

| Category | Technology | Version |
| - | - | - |
| Language | C++ | 23 |
| Build System | CMake | 3.21+ |
| Build Tools | Ninja | 1.13.2 |
| Build Toolchain | MinGW-w64 | 16.1.0 |

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>

## Build & Run

### Build

```sh
cmake -S src -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

The executable is located at `build/bin/oslab.exe`.

### Run

```powershell
.\build\bin\oslab.exe
```

You can also launch it with the **OSLab Debug** task in `tasks.json`.

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>

## License

Copyright (c) 2026 Fooxygen. Licensed under the [MIT License](LICENSE).

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>
