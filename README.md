This is `safe_sleep`, a drop-in replacement for the `safe_sleep.sh` script used by GitHub Actions.

### Motivation

`safe_sleep.sh` is used on platforms without coreutils. Unfortunately, it does the exact opposite of sleeping: it's a busy, and [occasionally infinite](https://github.com/actions/runner/issues/3792), loop. This causes global warming.

### Usage

Compile:
    
    musl-gcc -std=c99 -pedantic -static -O3 safe_sleep.c -o safe_sleep

Install:
    
    cp safe_sleep $SOMEWHERE/bin
    
Use:

    safe_sleep 1

### Portability

Any system implementing POSIX.1-2001, including Linux, Mac, the *BSD's, Haiku OS, WSL, etc. The code itself is standard C.

When compiled statically, no other file is needed at runtime, just the kernel it runs on. Otherwise, libc is needed.
