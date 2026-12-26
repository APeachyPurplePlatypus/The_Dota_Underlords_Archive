// src: disasm / public-domain stb_dxt.h (stb_compress_dxt_block; client.dll:0xa34340, 109 B)
// Callees: stb__InitDXT (0xa320d0), stb__CompressAlphaBlock (0xa31430), stb__CompressColorBlock (0xa31960).

extern void stb__InitDXT();
extern void stb__CompressAlphaBlock(unsigned char* dest, const unsigned char* src);
extern void stb__CompressColorBlock(unsigned char* dest, const unsigned char* src, int mode);

void stb_compress_dxt_block(unsigned char* dest, const unsigned char* src, int alpha, int mode)
{
    static int init = 1;
    if (init) {
        stb__InitDXT();
        init = 0;
    }

    if (alpha) {
        stb__CompressAlphaBlock(dest, src);
        dest += 8;
    }

    stb__CompressColorBlock(dest, src, mode);
}
