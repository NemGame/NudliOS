#ifndef LIBS_BARE_C
#define LIBS_BARE_C

#if defined(_MSC_VER)
#include <intrin.h>
#endif

#include <stdint.h>

static inline void _asm_outb(unsigned short port, unsigned char value)
{
#if defined(_MSC_VER)
    __outbyte(port, value);
#else
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
#endif
}

static inline unsigned char _asm_inb(unsigned short port)
{
#if defined(_MSC_VER)
    return __inbyte(port);
#else
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
#endif
}

static inline void _asm_outw(unsigned short port, unsigned short value)
{
#if defined(_MSC_VER)
    __outword(port, value);
#else
    __asm__ volatile ("outw %0, %1" : : "a"(value), "Nd"(port));
#endif
}

static inline unsigned short _asm_inw(unsigned short port)
{
#if defined(_MSC_VER)
    return __inword(port);
#else
    unsigned short value;
    __asm__ volatile ("inw %1, %0" : "=a"(value) : "Nd"(port));
    return value;
#endif
}

static inline void _asm_halt(void) {
    #if defined(_MSC_VER)
        __halt();
    #else
    __asm__ volatile ("hlt");
    #endif
}

static inline void _asm_pause(void) {
    #if defined(_MSC_VER)
        __pause();
    #else
    __asm__ volatile ("pause");
    #endif
}

static inline void _asm_outl(unsigned short port, unsigned int value) {
    #if defined(_MSC_VER)
        __outdword(port, value);
    #else
    __asm__ volatile ("outl %0, %1" : : "a"(value), "Nd"(port));
    #endif
}

static inline unsigned int _asm_inl(unsigned short port) {
    #if defined(_MSC_VER)
        return __indword(port);
    #else
    unsigned int value;
    __asm__ volatile ("inl %1, %0" : "=a"(value) : "Nd"(port));
    return value;
    #endif
}

#endif // LIBS_BARE_C