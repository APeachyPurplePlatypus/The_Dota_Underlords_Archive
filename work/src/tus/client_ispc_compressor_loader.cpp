// src: client.dll, "bitmap\ispc_compressor_loader.cpp": forwarders to the functions of ispc_texcomp.dll, which is loaded by the
//      first call. Area game.
#include "source2/bitmap_texcomp_loader.h"

// client.dll:0xa312f0
void CompressBlocksBC6H(const rgba_surface* src, uint8_t* dst, bc6h_enc_settings* settings) {
    if (LoadISPCTexComp()) {
        g_pfnCompressBlocksBC6H(src, dst, settings);
    }
}

// client.dll:0xa31330
void CompressBlocksBC7(const rgba_surface* src, uint8_t* dst, bc7_enc_settings* settings) {
    if (LoadISPCTexComp()) {
        g_pfnCompressBlocksBC7(src, dst, settings);
    }
}

// client.dll:0xa31370
void GetProfileBC6H(int nQuality, bc6h_enc_settings* settings) {
    if (LoadISPCTexComp()) {
        g_pfnGetProfileBC6H[nQuality](settings);
    }
}

// client.dll:0xa313b0
void GetProfileBC7(int nQuality, bool bAlpha, bc7_enc_settings* settings) {
    if (LoadISPCTexComp()) {
        if (bAlpha) {
            g_pfnGetProfileBC7Alpha[nQuality](settings);
        } else {
            g_pfnGetProfileBC7[nQuality](settings);
        }
    }
}
