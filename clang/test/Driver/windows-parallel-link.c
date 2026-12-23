// REQUIRES: system-windows, x86-registered-target, lld
// RUN: split-file %s %t
// RUN: %clang --target=x86_64-pc-windows-msvc -fuse-ld=lld -nostdlib \
// RUN:   -Wl,/entry:main,/subsystem:console %t/main.c %t/answer.c -o %t/ok.exe
// RUN: not %clang --target=x86_64-pc-windows-msvc -fuse-ld=lld -nostdlib -v \
// RUN:   -Wl,/entry:main,/subsystem:console %t/main.c %t/bad.c -o %t/bad.exe 2>&1 \
// RUN:   | FileCheck %s --implicit-check-not=-out: --implicit-check-not="linker command failed"

// A failed input must suppress the link, even if there are idle workers.
// CHECK: error: failed input

//--- main.c
int answer(void);
int main(void) { return answer() != 42; }

//--- answer.c
int answer(void) { return 42; }

//--- bad.c
#error failed input
