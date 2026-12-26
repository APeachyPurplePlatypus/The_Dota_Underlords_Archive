// src: RTTI (.?AVCDACInventoryManager@@ in client.dll;
//      str "png" @ 0xe3dc34, str "psd" @ 0xe3dc38,
//      str "panorama/images/%s_%s.vtex_c" @ 0xe3ddf8,
//      str "panorama/images/%s_png.vtex_c" @ 0xe3de18,
//      str ".png" @ 0xe3ddd4, str "GAME" @ 0xd00b70,
//      str "file://{images}/%s%s" @ 0xe3dde0;
//      imp:tier0.dll!V_GetFileExtension, imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!_V_StripExtension)
// Reconstructed Source 2 CDACInventoryManager Wave 14 methods (2 RVAs in client.dll, +412 B):
//   ResetItemSchema (0x8f28c0, 21 B), FormatPanoramaIconPath (0x6a7170, 391 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/dac_inventory.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) void _V_StripExtension(const char* in, char* out, int outLen);
}

struct InvSchemaView_t {
    void Reset(); // src: client.dll:0x918e20
};

struct CInvSchemaHelpers {
    static InvSchemaView_t* GetItemSchema(); // src: client.dll:0x918b80
};

class IBaseFileSystemView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual bool FileExists(const char* pFileName, const char* pPathID); // slot 10 (+0x50)
};

class IFullFileSystemPrimary {
public:
    virtual void v00();
};

class IFullFileSystemView : public IFullFileSystemPrimary, public IBaseFileSystemView {
};
extern IFullFileSystemView* g_pFullFileSystem; // src: client.dll:0x111bc20

// client.dll:0x8f28c0 (21 B)
void CDACInventoryManager::ResetItemSchema() {
    CInvSchemaHelpers::GetItemSchema()->Reset();
}

// client.dll:0x6a7170 (391 B)
CInvUtlString CDACInventoryManager::FormatPanoramaIconPath(const char* pszIconPath) {
    if (!pszIconPath) {
        return CInvUtlString("");
    }
    const char* pszExt = V_GetFileExtension(pszIconPath);
    CInvUtlString strCheckPath;
    const char* pszSuffix;
    if (pszExt && *pszExt && (V_stricmp_fast(pszExt, "png") == 0 || V_stricmp_fast(pszExt, "psd") == 0)) {
        char szBase[260];
        _V_StripExtension(pszIconPath, szBase, sizeof(szBase));
        strCheckPath.Format("panorama/images/%s_%s.vtex_c", szBase, pszExt);
        pszSuffix = "";
    } else {
        strCheckPath.Format("panorama/images/%s_png.vtex_c", pszIconPath);
        pszSuffix = ".png";
    }
    if (g_pFullFileSystem->FileExists(strCheckPath.Get(), "GAME")) {
        CInvUtlString strResult;
        strResult.Format("file://{images}/%s%s", pszIconPath, pszSuffix);
        return strResult;
    }
    return CInvUtlString("");
}
