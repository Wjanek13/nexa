#pragma once
[[noreturn]]
inline void exit(int status)
{
    __asm__ volatile (
        "syscall"
        :
        : "a"(60), "D"(status)
        : "rcx", "r11", "memory"
    );

    __builtin_unreachable();
}
