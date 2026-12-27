#!/bin/sh
set -eu
./scripts/build_all.sh
printf '\\n[TASK 5]\\n'; (cd Task05 && ./syscall_demo)
printf '\\n[TASK 6]\\n'; (cd Task06 && ./copybench)
printf '\\n[TASK 7]\\n'; (cd Task07 && ./shellsim)
printf '\\n[TASK 9]\\n'; (cd Task06 && ../Task09/mmap_copy input_10000.bin mmap_copy.bin)
printf '\\n[TASK 10]\\n'; ./Task10/process_thread_bench
