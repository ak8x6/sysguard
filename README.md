<div align="center">

# ⚙️ SysGuard

**A lightweight, POSIX-compliant Process Watchdog & Service Manager written in C**

[![Language](https://img.shields.io/badge/Language-C%20(C11)-blue?style=flat-square&logo=c)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS%20%7C%20BSD-lightgrey?style=flat-square&logo=linux)](https://www.kernel.org/)
[![License](https://img.shields.io/badge/License-MIT-green?style=flat-square)](./LICENSE)
[![Build](https://img.shields.io/badge/Build-Makefile-orange?style=flat-square)](./Makefile)
[![Standard](https://img.shields.io/badge/Standard-POSIX-blueviolet?style=flat-square)](https://pubs.opengroup.org/onlinepubs/9699919799/)

</div>

---

## 📖 Overview

**SysGuard** is a production-inspired process supervisor written from scratch in pure C, without any external libraries. It spawns, monitors, and automatically restarts managed services when they crash — similar in spirit to `systemd` or `supervisord`, but engineered at the system-call level for educational clarity and maximum control.

This project was built to demonstrate deep, practical knowledge of **Linux systems programming**, including process lifecycle management, POSIX signal handling, inter-process communication, and low-level file I/O — all concepts central to OS-level software engineering roles.

---

## ✨ Features

| Feature | Description |
|---|---|
| 🚀 **Service Launching** | Spawns each service as an isolated child process via `fork()` + `execvp()` |
| 🔁 **Auto-Recovery Watchdog** | Detects crashed services via `SIGCHLD` and instantly relaunches them |
| 🛡️ **Zombie Prevention** | Reaps all dead child processes using `waitpid()` with `WNOHANG` |
| 📡 **IPC Admin Interface** | Accepts runtime commands over a Named Pipe (FIFO) without blocking the main loop |
| ⚡ **Non-Blocking I/O** | Admin FIFO opened with `O_NONBLOCK` to keep the supervisor loop responsive |
| 📄 **Config-Driven** | Services are defined in a plain-text `services.conf` file — no recompilation needed |
| 🔒 **Graceful Shutdown** | Intercepts `SIGINT`, sends `SIGTERM` to all children, and cleans up IPC resources |
| 🧱 **Zero Dependencies** | Pure C11, POSIX system calls only — no `libevent`, no threads, no bloat |

---

## 🏗️ Architecture & Design

SysGuard is intentionally structured as a modular, multi-file C project to reflect real-world codebase organization.

```
sysguard/
├── include/
│   ├── ipc_admin.h         # FIFO admin interface declarations
│   ├── parser.h            # Config file parser declarations
│   └── process_manager.h   # Process lifecycle & signal handler declarations
├── src/
│   ├── main.c              # Entry point — wires all modules together
│   ├── ipc_admin.c         # Named pipe (FIFO) setup, polling, and teardown
│   ├── parser.c            # Low-level config file reader using open()/read()
│   └── process_manager.c   # fork/exec, SIGCHLD watchdog, graceful shutdown
├── services.conf           # Service definitions (one command per line)
├── Makefile                # Build system
└── LICENSE
```

### Core OS Concepts Demonstrated

**1. Process Management (`fork` / `execvp`)**
> Services are launched with `fork()` to create a child process and `execvp()` to replace its image with the target executable. Arguments are tokenized manually via `strtok()`, avoiding `system()` and shell injection vectors entirely. This preserves direct parent–child relationships, ensuring `SIGTERM` propagates correctly during shutdown and preventing orphan processes.

**2. Asynchronous Signal Handling (`sigaction`)**
> Signal handlers are installed using `sigaction()` instead of the deprecated `signal()` for reliable, portable behavior. `SIGCHLD` is caught to trigger async-safe process reaping. The `SA_RESTART` flag ensures that slow syscalls (like `sleep()`) are automatically restarted after signal delivery, avoiding spurious `EINTR` errors. `SIGINT` sets a `volatile sig_atomic_t` flag — the only async-signal-safe way to communicate state from a handler to the main loop.

**3. Zombie Reaping (`waitpid` with `WNOHANG`)**
> The `SIGCHLD` handler calls `waitpid(-1, &status, WNOHANG)` in a loop to collect all terminated children, preventing zombie process accumulation even under rapid crash-restart cycles.

**4. Inter-Process Communication — Named Pipes / FIFOs (`mkfifo`)**
> A FIFO at `sysguard.fifo` is created with `mkfifo()` and opened with `O_RDWR | O_NONBLOCK`. The `O_RDWR` trick keeps the read-end open even when no writer is present, preventing a blocking `open()` call. Non-blocking reads ensure the main supervisor loop is never stalled waiting for an admin command.

**5. Low-Level File I/O (`open` / `read` / `close`)**
> Configuration parsing bypasses `stdio` entirely, using raw POSIX file descriptors for efficient, low-overhead reading. The buffer is null-terminated after `read()` and parsed in-place with `strtok()`.

---

## 🚀 Getting Started

### Prerequisites

* A POSIX-compliant OS: **Linux**, **macOS**, or **BSD**
* `gcc` (GCC 7+ recommended)
* `make`

### Build

```bash
git clone https://github.com/ak8x6/sysguard.git
cd sysguard
make
```

The compiled binary will be placed at `./sysguard`.

### Configure Services

Edit `services.conf` — one command per line. Each line is a process SysGuard will manage:

```
sleep 100
sleep 200
```

> Replace with real executables (e.g., `./my-server`, `/usr/bin/python3 app.py`) on a POSIX system.

### Run

```bash
./sysguard
```

SysGuard will launch all configured services and begin monitoring them.

### Query the Admin Interface

In a **separate terminal**, query the live status of all managed processes:

```bash
echo "STATUS" > sysguard.fifo
```

SysGuard will print a formatted status table with each service's PID and command.

### Test Auto-Recovery

Find a managed PID from the status output, then kill it to simulate a crash:

```bash
kill -9 <PID>
```

SysGuard immediately detects the crash via `SIGCHLD`, reaps the zombie, and relaunches the service.

### Graceful Shutdown

Press `Ctrl+C` in the SysGuard terminal. It will:
1. Set the `shutting_down` flag
2. Send `SIGTERM` to all child processes
3. Wait for each child to exit (`waitpid`)
4. Clean up the FIFO and exit cleanly

### Clean Build Artifacts

```bash
make clean
```

---

## 🔍 Code Quality Notes

- All signal handlers use `sigaction()` with proper masking — **no race conditions**.
- `strncpy` with explicit null-termination guards against **buffer overflows** on all string operations.
- Command tokenization avoids `system()` entirely — **no shell injection vulnerability**.
- The `shutdown_services()` function resets `SIGCHLD` to `SIG_DFL` before waiting, preventing recursive handler invocation during teardown.
- FIFO is opened `O_RDWR` to solve the **blocking-open problem** that occurs when using separate read/write ends with no writer attached.

---

## 🧠 Key Skills Showcased

`C Systems Programming` · `POSIX API` · `Process Supervision` · `Signal Handling` · `IPC / Named Pipes` · `fork/exec model` · `Zombie Process Management` · `Non-Blocking I/O` · `Makefile Build Systems` · `Modular C Architecture`

---

## 📜 License

This project is licensed under the [MIT License](./LICENSE).

© 2024 Ahmad Kassem — [github.com/ak8x6](https://github.com/ak8x6)
