# 8086 OS Kernel — Part 2: Process Multiplexing & Scheduling (kernel2)
## Project Objectives
- Context Switching & Stack Framing: Analyze how salvar and restaurar save and restore per-process CPU registers and BP/SP pointers on independent process stacks during timer interrupts, as well as how crear_proces initializes fake stack frames for newly created processes.
- Concurrent Execution & Shared Code: Add a fourth process executing shared code (main1) with an independent stack, separating screen output regions using process identification and local stack variables.
- Priority-Based Scheduling: Modify the default Round-Robin scheduler (so_rr.c) to implement a fixed-priority preemptive scheduling policy using priority queues, and evaluate its behavior regarding starvation and deferred preemption.
- Decoupled Context Management: Refactor the kernel to use register-based stack pointer passing (salres21.as) instead of hardcoded PCB memory offsets, analyzing the benefits for nested interrupts and memory isolation limits in real-mode 8086.
