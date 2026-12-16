<a id="readme-top"></a>

简体中文 |
[English](./README.en.md)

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
    天津理工大学《操作系统》课程设计
  </p>

</div>

## 关于仓库

OSLab 是**天津理工大学计算机科学与工程学院**《操作系统》课程设计仓库。

OSLab 使用 C++ 模拟操作系统的处理机调度、存储器分配与回收和磁盘调度算法。仓库主要包含这些课程实验的实现，当前已实现：

- 实验 1：处理机调度算法模拟（动态优先数算法）；
- 实验 2：存储器分配与回收算法模拟（FF、BF、WF）；
- 实验 3：磁盘调度算法模拟（FCFS、SSTF、SCAN、CSCAN、NStepSCAN）；

要构建并运行程序，请参阅下文的 **编译与运行**。

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>

## 结构

| 目录 | 任务 |
| - | - |
| `src/common/` | 公共实现 |
| `src/tui/` | 终端控制、颜色高亮、按键读取与主菜单 |
| `src/lab1/defs/` | 实验 1：数据结构与默认参数 |
| `src/lab1/scheduler/` | 实验 1：动态优先数调度算法实现 |
| `src/lab1/view/` | 实验 1：页面与单步回放显示 |
| `src/lab2/defs/` | 实验 2：数据结构与默认参数 |
| `src/lab2/allocator/` | 实验 2：FF、BF、WF 分配与回收实现 |
| `src/lab2/view/` | 实验 2：页面与分区条显示 |
| `src/lab3/defs/` | 实验 3：数据结构与默认参数 |
| `src/lab3/scheduler/` | 实验 3：五种磁盘调度算法实现 |
| `src/lab3/view/` | 实验 3：页面与回放显示 |

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>

## 构建

| 类别 | 技术 | 版本 |
| - | - | - |
| 开发语言 | C++ | 23 |
| 构建系统 | CMake | 3.21+ |
| 构建工具 | Ninja | 1.13.2 |
| 构建工具链 | MinGW-w64 | 16.1.0 |

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>

## 编译与运行

### 编译

```sh
cmake -S src -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

可执行程序位于 `build/bin/oslab.exe`。

### 运行

```powershell
.\build\bin\oslab.exe
```

也可以使用 VS Code 的 `tasks.json` 中的 **OSLab Debug** 任务启动。

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>

## 许可证

Copyright (c) 2026 Fooxygen. Licensed under the [MIT License](LICENSE).

<p align="right"><a href="#readme-top">⭱ Back to top</a></p>
