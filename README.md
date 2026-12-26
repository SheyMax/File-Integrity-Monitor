# FMI - File Integrity Monitor

A lightweight C utility for monitoring the integrity of files and directories on Linux using the SHA-256 algorithm.

## Features

* **Recursive scan**: Automatic indexing of files within a directory and its subdirectories.
* **SHA-256 hashing**: Checksum calculation using the OpenSSL library (`libcrypto`).
* **Baseline**: Generation of a reference file (`baseline.txt`) containing initial file paths and hashes.
* **Periodic monitoring**: Checks performed at a configurable interval with terminal alerts upon detecting modifications.

## Prerequisites and Compilation

This project requires `gcc`, `make` and the OpenSSL development headers. On Debian/Ubuntu:

```bash
sudo apt install build-essential libssl-dev
```

Then compile from the root of the repository:

```bash
make
```

To remove the generated files, run `make clean`.

## Usage

Run the executable:

```bash
./fim
```

The interactive menu allows you to:
1. Select the files or directories to monitor.
2. Configure the check interval in seconds (1s by default).
3. Generate the baseline and start monitoring (`CTRL + C` to stop).

## Current Limitations

* **Detection scope**: The tool only detects content modifications on files already present during initialization (file creation, deletion, or renaming are not yet handled).
* **User input**: File paths containing spaces are not supported by the current menu.
* **Error handling**: Deleting a monitored file while the program is running may cause it to crash.
* **Detection method**: Verification relies on periodic polling (`sleep`) rather than system events.

## Planned Improvements (V2)

* Use the Linux `inotify` API for real-time, event-driven monitoring.
* Full file lifecycle management (creation, modification, deletion, permission changes).
* Support for command-line arguments.
* Proper signal handling (`SIGINT`) to ensure clean memory deallocation.
* Export logs in a standard format (Syslog / JSON) and secure the baseline file.