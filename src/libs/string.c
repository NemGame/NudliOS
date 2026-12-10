#ifndef LIBS_STRING_C
#define LIBS_STRING_C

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

char* toString(int value, char buffer[12]) {  // Enough to hold -2147483648 and null terminator
    int is_negative = value < 0;
    unsigned int uvalue = is_negative ? -value : value;
    int i = 0;

    char* buffer_ = buffer;

    if (uvalue == 0) {
        buffer_[i++] = '0';
    } else {
        while (uvalue > 0) {
            buffer_[i++] = '0' + (uvalue % 10);
            uvalue /= 10;
        }
        if (is_negative) {
            buffer_[i++] = '-';
        }
    }
    buffer_[i] = '\0';

    // Reverse the string
    for (int j = 0; j < i / 2; ++j) {
        char temp = buffer_[j];
        buffer_[j] = buffer_[i - j - 1];
        buffer_[i - j - 1] = temp;
    }
    return buffer_;
}

#endif // LIBS_STRING_C