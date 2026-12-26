#pragma once
// src: public/tier1/kv3.h;
//      str "BentNormalData", "_class", "Failed to save unsupported class";
//      verified against server.dll:0xb73010, 0xb63970, 0xba3880 &
//                       client.dll:0xabfe30, 0xab15b0, 0xaf2930.
// Standalone Source 2 paired KeyValues3 format conversion & config loader helpers header
// (reads frozen tier1/kv3.h and tier1_kv3_helpers_p22.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1_kv3_helpers_p22.h"

// ---------------------------------------------------------------------------
// 1. ConvertRemoveBentNormalData (server:0xb73010 / client:0xabfe30, 218 B x2)
// ---------------------------------------------------------------------------
int ConvertRemoveBentNormalData(CKV3FormatConversionContext* pCtx);

// ---------------------------------------------------------------------------
// 2. SaveUnsupportedKV3Class (server:0xb63970 / client:0xab15b0, 196 B x2)
// ---------------------------------------------------------------------------
extern void ReportKV3SaveError(void* pErrCtx, const char* pszFmt, ...); // src: server:0xb63b30
extern void SetKV3ToEmptyTable(KeyValues3* pKV);                        // src: server:0xb62d50
bool SaveUnsupportedKV3Class(void* pErrCtx, KeyValues3* pKV, int32_t eMode, const char* pszClassName);

// ---------------------------------------------------------------------------
// 3. CKV3TextConfigLoader::LoadFromText (server:0xba3880 / client:0xaf2930, 96 B x2)
// ---------------------------------------------------------------------------
class CKV3TextConfigLoader {
public:
    void ApplyKV3(const KeyValues3* pKV);   // src: server:0xba36a0
    void LoadFromText(const char* pszText); // 96 B x2
};
