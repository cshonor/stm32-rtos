/* minilib.c —— 内核要的 memcpy/memset（tasks.c 清 TCB、heap_4.c 的 pvPortCalloc）
 *
 * 裸机没有 libc：这两个函数由内核调用，链接时必须有定义。
 * 刻意写得“笨”：不碰任何寄存器约定之外的东西，-O2 下编译器会内联掉大部分。
 */
#include <stddef.h>

void *memset(void *dst, int c, size_t n)
{
    unsigned char *p = (unsigned char *)dst;
    while (n--) { *p++ = (unsigned char)c; }
    return dst;
}

void *memcpy(void *dst, const void *src, size_t n)
{
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    while (n--) { *d++ = *s++; }
    return dst;
}
