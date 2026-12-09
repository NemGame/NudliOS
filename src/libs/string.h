#ifndef LIBS_STRING_H
#define LIBS_STRING_H

char* toHexString(int value, char* buffer) {
    const char* hexDigits = "0123456789ABCDEF";
    buffer[0] = '0';
    buffer[1] = 'x';
    for (int i = 0; i < 8; ++i) {
        buffer[9 - i] = hexDigits[value & 0xF];
        value >>= 4;
    }
    buffer[10] = '\0';
    return buffer;
}

#endif // LIBS_STRING_H