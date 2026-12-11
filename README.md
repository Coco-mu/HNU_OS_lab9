# 实验九 操作系统安全与 Shell

> **仓库说明**：本仓库包含实验源码、作业代码/记录、官网原文存档、终端操作指南与实验截图（**不含实验报告文档**）。

> **说明：课程官网原将“操作系统安全”（`lab10/index.html`）与“Shell”（官网作业标题写作“lab9 作业”）分列为两页，实际二者同属实验九（共九个实验）。现已合并整理为本目录，保留两部分的全部源码、作业、说明文档与截图。**
>
> **状态：**
> - **操作系统安全部分（正文上篇，图2～图8，表1～表2）**：官网页面仍标记为“(待完善...)”，已完成官网实测截图与静态安全体系梳理。
> - **Shell 部分（正文下篇，图1 工具链及图9～图19，表3～表4）**：已按官网指导书完成报告（保留官网原章节标题“lab9 作业”）与本地 QEMU 交互实测。
> - **全部截图**：统一归档为 `实验截图/图01.png`～`图19.png`，与实验报告正文图号一一对应。

---

## 一、实验目的

1. **操作系统安全（静态体系梳理）**：结合实验一至实验九已有源码，从硬件层、内核层、接口层与应用层梳理内核安全机制，并定位实际代码薄弱点。
2. **Shell（交互系统实现）**：将 PL011 串口接收中断（IRQ 33）、272 字节环形缓冲区、`sem_uart_rx` 信号量、Shell 任务（优先级 9）与系统 Tick 组合为可交互最小 Shell，并验证实用指令 `top` 与 `tick`。

---

## 二、目录结构

```text
HNU_OS_lab9/
|-- README.md
|-- 验收终端操作.md
|-- 官方网页原文.rst
|-- src/
|   |-- CMakeLists.txt
|   |-- aarch64-qemu.ld
|   |-- main.c
|   |-- bsp/（含 print.c、prt_exc.c、hwi_init.c、timer.c、start.S 等）
|   |-- include/（含 prt_shell.h、prt_sem.h、prt_task.h、prt_tick.h 等）
|   |-- kernel/（sem/、task/prt_task.c、sched/、tick/prt_tick.c）
|   `-- shell/（CMakeLists.txt、shmsg.c）
|-- 作业/
|   |-- 官网状态.md
|   `-- 有用指令.md
`-- 实验截图/（图01.png～图19.png，与正文图号一一对应）
```

---

## 三、操作系统安全部分：页面现状与关键结论

课程官网操作系统安全页面（在线对应 `lab10/index.html`）仅给出操作系统安全重要性的引言并标注“(待完善...)”，未发布具体代码任务、命令或作业，因此本部分无独立内核构建流程，不虚构未发布任务。

报告依据课程全部实验源码，从四层梳理安全机制并指出实际代码薄弱点：

| 层次 | 课程中的对应机制 | 当前薄弱点与改进方向 |
|---|---|---|
| 硬件层 | 实验八 MMU 页表分区与内存属性、实验一 ELF 段布局 | 当前工程全区 `RWX` 映射，应按只读/不可执行细分 `AP`、`PXN`、`UXN` |
| 内核层 | 实验四 EL0/EL1 特权级与 `SVC` 陷入、实验五/七中断与信号量 | 需保证临界区与同步约束，防止竞态损坏内核状态 |
| 接口层 | 实验二 `PRT_Printf` 512 字节上限、实验九 Shell 命令解析 | `shmsg.c` 前缀匹配过宽、`cmd[idx++]` 缺上界检查，须全串比对并限长 |
| 应用层 | 最小权限原则与可控功能范围 | 限制高权限接口暴露面并完善失败处理路径 |

---

## 四、Shell 部分：怎么跑与关键结论

### 怎么跑

1. 执行 `export PATH="/opt/homebrew/opt/lld/bin:$PATH"`、`cmake -S src -B build`、`cmake --build build` 构建 `build/miniEuler`。
2. 启动 QEMU 等待 `miniEuler #` 提示符：
   `qemu-system-aarch64 -machine virt,gic-version=2 -m 1024M -cpu cortex-a53 -nographic -kernel build/miniEuler`
3. 依次输入 `top` 回车、`tick` 回车，观察任务表与实时 Tick 输出。
4. 按 `Ctrl-A` 松开后按 `X` 正常退出 QEMU。

### 关键结论

| 内容 | 结论 |
|---|---|
| 接收与缓冲 | `OsUartRxHandle` 将字符写入 272 字节环形缓冲 `shellBuf` 并 `PRT_SemPost(sem_uart_rx)` |
| 解析与回显 | `ShellTask` 在 `PRT_SemPend` 唤醒后读缓冲、回显，遇到 `\r`（CR）分发命令 |
| `top`（作业核心指认） | `OsDisplayTasksInfo` 遍历 `g_runQueue`，实测输出 PID 1（优先级 63，栈 4096）、PID 0（优先级 9，栈 4096），`Total 2 tasks` |
| `tick`（配套验证） | `OsDisplayCurTick` 读取 `g_uniTicks`，本次实测输出 `Current Tick: 2576`（随运行时间递增） |
| 已知局限 | 前缀比较过宽、`cmd[idx++]` 缺上界保护，且自动化脚本输入须用 `\r` 而非 `\n` |

### 材料对应关系

| 文件 | 对应内容 |
|---|---|
| `src/include/prt_shell.h`、`src/bsp/print.c`、`prt_exc.c` | 控制块定义与串口接收中断通路 |
| `src/shell/shmsg.c`、`src/shell/CMakeLists.txt` | Shell 任务主循环与构建接入 |
| `src/kernel/task/prt_task.c`、`src/kernel/tick/prt_tick.c` | `top` 与 `tick` 显示函数实现 |
| `作业/官网状态.md`、`作业/有用指令.md` | 官网状态说明与 Shell 作业说明记录 |
| `实验截图/图01.png`～`图19.png` | 全部工具链、官网实测、代码、原理示意图与 QEMU 交互实测截图（图01 为工具链，图02～图08 为操作系统安全，图09～图19 为 Shell） |

GitHub 仓库：
- 操作系统安全：<https://github.com/Coco-mu/HNU_OS_lab9>
- Shell：<https://github.com/Coco-mu/HNU_OS_lab10>
