// src: RTTI .?AVCPanoramaVideoPlayer@panorama@@ (vtable client.dll:0xcdc340, slot 2); str "GAME".
// guess: method, member, and helper interface names (as in 0xbb27b0_CPanoramaVideoPlayer_ShutdownMedia.cpp).
#include "source2/filesystem.h"
#include "source2/panorama/iuiengine.h"

extern IFileSystem* g_pFullFileSystem; // src: client.dll:0x111bc20

namespace panorama {

class IVideoStreamSource {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual bool Load(const char* pszPath) = 0; // slot 2 (+0x10)
};

class CPanoramaVideoPlayer {
public:
    bool Load(const char* pszURL); // src: client.dll:0xbb17b0

    uint64_t m_pUnk00;             // +0x00
    uint64_t m_pUnk08;             // +0x08
    uint64_t m_pUnk10;             // +0x10
    IVideoStreamSource* m_pStream; // +0x18
};
static_assert(offsetof(CPanoramaVideoPlayer, m_pStream) == 0x18, "m_pStream");

// client.dll:0xbb17b0 (243 B)
bool CPanoramaVideoPlayer::Load(const char* pszURL) {
    if (!m_pStream) {
        return false;
    }
    CUtlString strPath = g_pUIEngine->ResolvePath(pszURL);
    char szFullPath[4096];
    if (g_pFullFileSystem->RelativePathToFullPath(strPath, "GAME", szFullPath, sizeof(szFullPath))) {
        strPath = szFullPath;
    }
    return m_pStream->Load(strPath);
}

} // namespace panorama
