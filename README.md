🌐 **Language:** **English** | [Polski](README.pl.md)

# Linux File Integrity Monitor (FIM) & Incident Registry

A console-based tool written in C for monitoring the integrity of critical files and directories on Linux systems (File Integrity Monitoring), integrated with a local security incident registry.

## Key Features

* **Baseline Database (`baseline.json`)** – collects and stores system metadata retrieved via `lstat()` (permissions, owner `UID`, file size, inode number, modification time) alongside **SHA-256** checksums.
* **Scanning & Anomaly Detection** – compares the current disk state against the saved baseline and recursively traverses directories (`opendir` / `readdir`). The program detects:
  * file content modification (SHA-256 hash mismatch),
  * permission changes (e.g., adding `SUID`/`SGID` bits or world-writable permissions),
  * file ownership changes (`UID`),
  * deletion of a monitored file,
  * creation of new files inside a monitored directory.
* **Incident Registry (`incidents.json`)** – automatic classification of detected events (severity scale 1–10, `NEW` status), filtering, sorting, status updates (`VERIFIED` / `FALSE_POSITIVE`), adding notes, and automatic baseline updates upon accepting a safe change.
* **Reporting & Statistics** – overview of monitored resources and open alerts, plus exporting a summary to a plain-text file (`raport_fim.txt`).

## Requirements

* Operating System: **Linux** (or WSL 2)
* Compiler: **GCC** (C11 standard or newer)
* Cryptographic Library: **OpenSSL** (`libssl-dev`) for SHA-256 hash computation

Installing dependencies on Debian/Ubuntu-based systems:

```bash
sudo apt update && sudo apt install -y build-essential libssl-dev
```

## Build & Run

```bash
# Clone the repository
git clone https://github.com/your-username/linux-fim.git
cd linux-fim

# Compile
gcc -Wall -Wextra -O2 src/*.c -o fim -lcrypto

# Run the application
./fim
```

## Menu Structure

1. **File Baseline Management (`baseline.json`)**
   * `1.1` Add file or directory
   * `1.2` Show monitored files (table + search)
   * `1.3` Remove from monitoring
   * `1.4` Update baseline
2. **File Scanning**
   * `2.1` Run integrity check
3. **Incident Registry (`incidents.json`)**
   * `3.1` Browse incidents (filtering and sorting)
   * `3.2` Review incident (change status + add note)
   * `3.3` Accept change as safe (`FALSE_POSITIVE` + baseline update)
   * `3.4` Delete closed incidents
4. **Statistics & Report**
   * `4.1` Show statistics
   * `4.2` Export report to file (`raport_fim.txt`)
0. **Exit**
   * `0.1` Save data, free memory, and exit

## Project Structure

```text
.
├── src/               # C source code (.c / .h)
├── baseline.json      # Monitored files baseline (auto-generated)
├── incidents.json     # Detected incidents registry (auto-generated)
├── raport_fim.txt     # Exported plain-text report
├── README.md          # Project documentation (English)
└── README.pl.md       # Project documentation (Polish)
```