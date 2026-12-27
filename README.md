# CSA04 Operating Systems – CO1 Assignment

**Repository name:** `CSA04-<RegisterNumber>-Assignment1`

## Student details
- Name: [Enter your name]
- Register number: [Enter your register number]
- Course: CSA04 Operating Systems

## Environment used to prepare and test
gcc (Debian 14.2.0-19) 14.2.0
PRETTY_NAME="Debian GNU/Linux 13 (trixie)"
Linux 6.18.64
Compiler: GCC 14.2.0 (Debian 14.2.0-19).

## Build
```bash
bash scripts/build_all.sh
```
Equivalent compile commands:
```bash
gcc -std=c11 -Wall -Wextra -O2 Task05/syscall_demo.c -o Task05/syscall_demo
gcc -std=c11 -Wall -Wextra -O2 Task06/copybench.c -o Task06/copybench
gcc -std=c11 -Wall -Wextra -O2 Task07/shellsim.c -o Task07/shellsim
gcc -std=c11 -Wall -Wextra -O2 -pthread Task10/process_thread_bench.c -o Task10/process_thread_bench
gcc -std=c11 -Wall -Wextra -O2 Task09/mmap_copy.c -o Task09/mmap_copy
```
## Run all
```bash
bash scripts/run_all.sh
```
## Task index
- Task01: ranked hospital environment requirements (requirements.csv).
- Task02: OS type decisions and rejected alternatives (report).
- Task03: kernel structure evaluation (report).
- Task04: OS services and security (report).
- Task05: direct open/read/write system-call demo.
- Task06: read/write copy benchmark for 1, 512 and 4096-byte buffers.
- Task07: fork/exec/wait shell-style demonstration.
- Task08: CPU modes, interrupts and protection notes.
- Task09: mmap file-copy alternative.
- Task10: 1000-process versus 1000-thread benchmark.
- Task11: defended complete OS plan (report).
- Task12: remote monitoring/cloud adaptation (report and security_architecture.txt).

## Evidence
See `evidence/`. `strace` was unavailable in the build container; on Ubuntu/Debian install it with `sudo apt install strace`, then run:
```bash
strace -c -e trace=read,write ./Task06/copybench
/usr/bin/time -v ./Task10/process_thread_bench
```
Save your own output and screenshots. Timings vary by machine.

## Submission cautions
Replace identity placeholders, use your own Linux execution evidence, create at least one Git commit per task, and share the repository with course faculty. The code/report are learning materials; understand and verify them before submission.
