// src: client.dll, "bitmap\ati_compress_loader.cpp": forwarders to the functions of ati_compress_wrapper.dll, which is loaded by
//      the first call. Area game.
#include "source2/bitmap_texcomp_loader.h"

// client.dll:0xa30fd0
ATI_TC_DWORD ATI_TC_CalculateBufferSize(const ATI_TC_Texture* pTexture) {
    LoadAtiCompress();
    return g_pfnATI_TC_CalculateBufferSize(pTexture);
}

// client.dll:0xa30ff0
ATI_TC_ERROR ATI_TC_ConvertTexture(const ATI_TC_Texture* pSourceTexture, ATI_TC_Texture* pDestTexture,
                                   const ATI_TC_CompressOptions* pOptions, ATI_TC_Feedback_Proc pFeedbackProc,
                                   uint64_t pUser1, uint64_t pUser2) {
    LoadAtiCompress();
    return g_pfnATI_TC_ConvertTexture(pSourceTexture, pDestTexture, pOptions, pFeedbackProc, pUser1, pUser2);
}
