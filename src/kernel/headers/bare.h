#ifndef LIBS_BARE_H
#define LIBS_BARE_H

#if defined(_MSC_VER)
#include <intrin.h>
#endif

#include <stdint.h>

static inline void _asm_outb(unsigned short port, unsigned char value);

static inline unsigned char _asm_inb(unsigned short port);

static inline void _asm_outw(unsigned short port, unsigned short value);

static inline unsigned short _asm_inw(unsigned short port);

static inline void _asm_halt(void);

static inline void _asm_pause(void);

static inline void _asm_outl(unsigned short port, unsigned int value);

static inline unsigned int _asm_inl(unsigned short port);

#endif // LIBS_BARE_H