// src: Source SDK tier1/strtools.cpp (V_binarytohex / V_hextobinary, verified against client.dll:0xc213c0 & 0xc21450)
#include <stdint.h>
#include <string.h>

extern "C" {
__declspec(dllimport) int V_snprintf(char *pDest, int destLen, const char *pFormat, ...);
__declspec(dllimport) char *_V_strncat(char *pDest, const char *pSrc, int destBufferSize, int max_chars_to_copy);
}

static inline unsigned char V_nibble(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return '0';
}

void V_binarytohex(const uint8_t *in, int inputbytes, char *out, int outsize) {
    char doublet[10];
    out[0] = 0;
    for (int i = 0; i < inputbytes; i++) {
        uint8_t c = in[i];
        V_snprintf(doublet, sizeof(doublet), "%02x", c);
        _V_strncat(out, doublet, outsize, -1);
    }
}

void V_hextobinary(const char *in, int numchars, uint8_t *out, int maxoutputbytes) {
    int len = (int)strlen(in);
    numchars = len < numchars ? len : numchars;
    numchars &= ~1;

    memset(out, 0, maxoutputbytes);

    uint8_t *p = out;
    for (int i = 0; i < numchars && (p - out) < maxoutputbytes; i += 2, p++) {
        *p = (V_nibble(in[i]) << 4) | V_nibble(in[i + 1]);
    }
}
