#pragma once
// src: client.dll, the two texture compressor libraries that the bitmap code loads on first use: ispc_texcomp.dll (source path
//      "bitmap\ispc_compressor_loader.cpp", function name "LoadISPCTexComp") and ati_compress_wrapper.dll. Types and names of the
//      forwarded functions: public headers ispc_texcomp.h and ATI_Compress.h; the import names are strings in the module.
#include <stdint.h>

// ispc_texcomp.h
struct rgba_surface {
    uint8_t* ptr;
    int32_t width;
    int32_t height;
    int32_t stride;
};
struct bc6h_enc_settings;
struct bc7_enc_settings;

typedef void (*CompressBlocksBC6H_t)(const rgba_surface* src, uint8_t* dst, bc6h_enc_settings* settings);
typedef void (*CompressBlocksBC7_t)(const rgba_surface* src, uint8_t* dst, bc7_enc_settings* settings);

typedef void (*GetProfile_bc6h_t)(bc6h_enc_settings* settings);
typedef void (*GetProfile_bc7_t)(bc7_enc_settings* settings);

extern CompressBlocksBC6H_t g_pfnCompressBlocksBC6H; // src: client.dll:0x1117110; guess: name
extern CompressBlocksBC7_t g_pfnCompressBlocksBC7;   // src: client.dll:0x1117108; guess: name

bool LoadISPCTexComp(); // src: client.dll:0xa31040

void CompressBlocksBC6H(const rgba_surface* src, uint8_t* dst, bc6h_enc_settings* settings); // client.dll:0xa312f0
void CompressBlocksBC7(const rgba_surface* src, uint8_t* dst, bc7_enc_settings* settings);   // client.dll:0xa31330

// The profile functions of the library for the six quality steps, fastest first. The bc7 names have no "bc7" in the library
// ("GetProfile_ultrafast", "GetProfile_alpha_ultrafast", ...). guess: names of the tables and of the two functions below.
const int k_nTexCompQualityCount = 6;
extern GetProfile_bc6h_t g_pfnGetProfileBC6H[k_nTexCompQualityCount];   // src: client.dll:0x11170d8
extern GetProfile_bc7_t g_pfnGetProfileBC7[k_nTexCompQualityCount];      // src: client.dll:0x1117078
extern GetProfile_bc7_t g_pfnGetProfileBC7Alpha[k_nTexCompQualityCount]; // src: client.dll:0x11170a8

void GetProfileBC6H(int nQuality, bc6h_enc_settings* settings);              // client.dll:0xa31370
void GetProfileBC7(int nQuality, bool bAlpha, bc7_enc_settings* settings);   // client.dll:0xa313b0

// ATI_Compress.h
struct ATI_TC_Texture;
struct ATI_TC_CompressOptions;
typedef uint32_t ATI_TC_DWORD;
enum ATI_TC_ERROR : int32_t { ATI_TC_OK = 0 };
typedef bool (*ATI_TC_Feedback_Proc)(float fProgress, uint64_t pUser1, uint64_t pUser2);

typedef ATI_TC_ERROR (*ATI_TC_ConvertTexture_t)(const ATI_TC_Texture* pSourceTexture, ATI_TC_Texture* pDestTexture,
                                                const ATI_TC_CompressOptions* pOptions, ATI_TC_Feedback_Proc pFeedbackProc,
                                                uint64_t pUser1, uint64_t pUser2);
typedef ATI_TC_DWORD (*ATI_TC_CalculateBufferSize_t)(const ATI_TC_Texture* pTexture);

extern ATI_TC_ConvertTexture_t g_pfnATI_TC_ConvertTexture;           // src: client.dll:0x1117058; guess: name
extern ATI_TC_CalculateBufferSize_t g_pfnATI_TC_CalculateBufferSize; // src: client.dll:0x1117060; guess: name

void LoadAtiCompress(); // src: client.dll:0xa30df0

ATI_TC_DWORD ATI_TC_CalculateBufferSize(const ATI_TC_Texture* pTexture); // client.dll:0xa30fd0
ATI_TC_ERROR ATI_TC_ConvertTexture(const ATI_TC_Texture* pSourceTexture, ATI_TC_Texture* pDestTexture,
                                   const ATI_TC_CompressOptions* pOptions, ATI_TC_Feedback_Proc pFeedbackProc,
                                   uint64_t pUser1, uint64_t pUser2); // client.dll:0xa30ff0
