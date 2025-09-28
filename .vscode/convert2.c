#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <ctype.h>

// Helper: Convert a 32-bit unsigned int to a binary string
void to_32bit_binary(uint32_t value, char *out) {
    for (int i = 31; i >= 0; i--) {
        out[31 - i] = ((value >> i) & 1) ? '1' : '0';
    }
    out[32] = '\0'; // null terminator
}

// 1. oct_to_bin: Convert Octal to Binary (3 bits per digit)
void oct_to_bin(const char *oct, char *out) {
    int pos = 0;
    while (*oct) {
        char digit = *oct - '0';
        out[pos++] = (digit & 4) ? '1' : '0';
        out[pos++] = (digit & 2) ? '1' : '0';
        out[pos++] = (digit & 1) ? '1' : '0';
        oct++;
    }
    out[pos] = '\0';
}

// 2. hex_to_bin: Convert Hexadecimal to Binary (4 bits per digit)
void hex_to_bin(const char *hex, char *out) {
    int pos = 0;
    while (*hex) {
        char c = *hex;
        int value;

        if (c >= '0' && c <= '9') value = c - '0';
        else if (c >= 'A' && c <= 'F') value = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f') value = c - 'a' + 10;
        else {
            out[0] = '\0'; // invalid char
            return;
        }

        out[pos++] = (value & 8) ? '1' : '0';
        out[pos++] = (value & 4) ? '1' : '0';
        out[pos++] = (value & 2) ? '1' : '0';
        out[pos++] = (value & 1) ? '1' : '0';
        hex++;
    }
    out[pos] = '\0';
}

// 3. oct_to_hex: Convert Octal → Binary → Hex
void oct_to_hex(const char *oct, char *out) {
    char binary[100] = {0};
    oct_to_bin(oct, binary);

    // Pad binary string to make its length a multiple of 4
    int len = strlen(binary);
    int pad = (4 - (len % 4)) % 4;

    char padded_bin[100] = {0};
    memset(padded_bin, '0', pad);
    strcpy(padded_bin + pad, binary);

    // Convert binary to hex (4 bits per digit)
    int out_pos = 0;
    for (int i = 0; i < strlen(padded_bin); i += 4) {
        int value = 0;
        for (int j = 0; j < 4; j++) {
            value = (value << 1) + (padded_bin[i + j] - '0');
        }
        if (value < 10)
            out[out_pos++] = '0' + value;
        else
            out[out_pos++] = 'A' + (value - 10);
    }
    out[out_pos] = '\0';
}

// 4. to_sign_magnitude: Sign bit + magnitude
void to_sign_magnitude(int32_t n, char *out) {
    uint32_t result;
    if (n >= 0) {
        result = (uint32_t)n;
    } else {
        result = (uint32_t)(-n);
        result |= (1u << 31);  // Set sign bit
    }
    to_32bit_binary(result, out);
}

// 5. to_ones_complement: Flip all bits for negative
void to_ones_complement(int32_t n, char *out) {
    uint32_t result;
    if (n >= 0) {
        result = (uint32_t)n;
    } else {
        result = ~(uint32_t)(-n);  // Flip bits
    }
    to_32bit_binary(result, out);
}

// 6. to_twos_complement: Flip bits + 1
void to_twos_complement(int32_t n, char *out) {
    uint32_t result = (uint32_t)n;
    to_32bit_binary(result, out);
}
