#define STDOUT 1

extern long sys_write(long fd, const void* buf, long count);

void print(const char *c) { // WOOHOOO PRINT
    if(!c)
        return;
    long long len = 0;
    while(*(c+len) != 0) {
        len++;
    }
    sys_write(STDOUT, c, len);
}