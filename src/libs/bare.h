#ifndef LIBS_BARE_H
#define LIBS_BARE_H

#if defined(_MSC_VER)
#include <intrin.h>
#endif

static inline void outb(unsigned short port, unsigned char value)
{
#if defined(_MSC_VER)
    __outbyte(port, value);
#else
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
#endif
}

static inline unsigned char inb(unsigned short port)
{
#if defined(_MSC_VER)
    return __inbyte(port);
#else
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
#endif
}

#endif // LIBS_BARE_H