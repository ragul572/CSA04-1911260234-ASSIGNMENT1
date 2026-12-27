#!/bin/sh
set -eu
CC=${CC:-gcc}
CFLAGS="-std=c11 -Wall -Wextra -O2"
$CC $CFLAGS Task05/syscall_demo.c -o Task05/syscall_demo
$CC $CFLAGS Task06/copybench.c -o Task06/copybench
$CC $CFLAGS Task07/shellsim.c -o Task07/shellsim
$CC $CFLAGS -pthread Task10/process_thread_bench.c -o Task10/process_thread_bench
$CC $CFLAGS Task09/mmap_copy.c -o Task09/mmap_copy
printf 'Build complete.\\n'
