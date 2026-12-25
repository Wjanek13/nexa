static inline long syscall(
    long number,
    long arg1,
    long arg2,
    long arg3,
    long arg4,
    long arg5,
    long arg6
) {
    register long r10 asm("r10") = arg4;
    register long r8  asm("r8")  = arg5;
    register long r9  asm("r9")  = arg6;

    long result;

    asm volatile (
        "syscall"
        : "=a"(result)
        : "a"(number),
          "D"(arg1),
          "S"(arg2),
          "d"(arg3),
          "r"(r10),
          "r"(r8),
          "r"(r9)
        : "rcx", "r11", "memory"
    );

    return result;
}

#define SYS_READ    0
#define SYS_WRITE   1
#define SYS_OPEN    2
#define SYS_CLOSE   3
#define SYS_LSEEK   8
#define SYS_MMAP    9
#define SYS_MUNMAP  11
#define SYS_BRK     12
#define SYS_GETPID  39
#define SYS_GETUID  102
#define SYS_GETGID  104
#define SYS_UNLINK  87
#define SYS_MKDIR   83
#define SYS_GETCWD  79
#define SYS_EXIT    60

long sys_read(long fd, void* buf, long count) {
    return syscall(SYS_READ, fd, (long)buf, count, 0, 0, 0);
}

long sys_write(long fd, const void* buf, long count) {
    return syscall(SYS_WRITE, fd, (long)buf, count, 0, 0, 0);
}

long sys_open(const char* path, long flags, long mode) {
    return syscall(SYS_OPEN, (long)path, flags, mode, 0, 0, 0);
}

long sys_close(long fd) {
    return syscall(SYS_CLOSE, fd, 0, 0, 0, 0, 0);
}

long sys_lseek(long fd, long offset, long whence) {
    return syscall(SYS_LSEEK, fd, offset, whence, 0, 0, 0);
}

long sys_mmap(
    void* addr,
    long length,
    long prot,
    long flags,
    long fd,
    long offset
) {
    return syscall(SYS_MMAP, (long)addr, length, prot, flags, fd, offset);
}

long sys_munmap(void* addr, long length) {
    return syscall(SYS_MUNMAP, (long)addr, length, 0, 0, 0, 0);
}

long sys_brk(void* addr) {
    return syscall(SYS_BRK, (long)addr, 0, 0, 0, 0, 0);
}

long sys_getpid(void) {
    return syscall(SYS_GETPID, 0, 0, 0, 0, 0, 0);
}

long sys_getuid(void) {
    return syscall(SYS_GETUID, 0, 0, 0, 0, 0, 0);
}

long sys_getgid(void) {
    return syscall(SYS_GETGID, 0, 0, 0, 0, 0, 0);
}

long sys_unlink(const char* path) {
    return syscall(SYS_UNLINK, (long)path, 0, 0, 0, 0, 0);
}

long sys_mkdir(const char* path, long mode) {
    return syscall(SYS_MKDIR, (long)path, mode, 0, 0, 0, 0);
}

long sys_getcwd(char* buf, long size) {
    return syscall(SYS_GETCWD, (long)buf, size, 0, 0, 0, 0);
}

[[noreturn]]
void sys_exit(unsigned char status) {
    syscall(SYS_EXIT, status, 0, 0, 0, 0, 0);
    __builtin_unreachable();
}