/* syscalls_simple.c - 极简系统调用实现 */
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "usart.h"
/* 串口输出函数（在 main.c 中实现）*/
extern void uart_send(const char *data, uint32_t len);

/* 只需要实现 _write 和 _sbrk */
int _write(int file, const char *ptr, int len) {
    /* file: 0=stdin, 1=stdout, 2=stderr */
    if (file == 1 || file == 2) {
        // uart_send(ptr, len);
        HAL_UART_Transmit(&huart2,(const uint8_t *)ptr,len,100000);
        return len;
    }
    return -1;
}

/* 防止标准库使用自己的堆 */
void *_sbrk(int incr) {
    (void)incr;
    return (void *)-1;  /* 返回错误 */
}

/* 可选：其他桩函数 */
int _read(int file, char *ptr, int len) { (void)file; (void)ptr; (void)len; return 0; }
int _close(int file) { (void)file; return -1; }
int _fstat(int file, void *st) { (void)file; (void)st; return 0; }
int _isatty(int file) { (void)file; return 1; }
int _lseek(int file, int offset, int whence) { (void)file; (void)offset; (void)whence; return 0; }