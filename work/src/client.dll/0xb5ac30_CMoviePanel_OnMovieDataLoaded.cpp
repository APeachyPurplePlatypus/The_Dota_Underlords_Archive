// src: RTTI (.?AVCMoviePanel@panorama@@ in client.dll, vtable 0xccf3e0),
//      CSmartPtr<CPanoramaVideoPlayer> from 0xb55e80_CMoviePanel_Dtor.cpp.
// Reconstructed panorama::CMoviePanel::OnMovieDataLoaded (client.dll:0xb5ac30, 333 B) // src: guess - name
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>
#include "include/w252_refcount.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

class IVideoPlayer {
public:
    virtual ~IVideoPlayer() {}                                  // slot 0 (+0x00)
    virtual bool LoadFromBuffer(void* pData, int nSize) = 0;    // slot 1 (+0x08) guess
    virtual void Slot2() = 0;                                   // slot 2 (+0x10)
    virtual void Play() = 0;                                    // slot 3 (+0x18) guess
    virtual void Slot4() = 0;                                   // slot 4 (+0x20)
    virtual void Pause() = 0;                                   // slot 5 (+0x28) guess
    virtual void Slot6() = 0;                                   // slot 6 (+0x30)
    virtual void Slot7() = 0;                                   // slot 7 (+0x38)
    virtual void SetRepeat(bool bRepeat) = 0;                   // slot 8 (+0x40) guess
    virtual void SetHeight(int nHeight) = 0;                    // slot 9 (+0x48) guess
};

namespace panorama {

class IMovieMediaSystem { // src: guess - global interface at client.dll:0x111bc30
public:
    virtual void Unk_00() = 0; virtual void Unk_01() = 0; virtual void Unk_02() = 0; virtual void Unk_03() = 0;
    virtual void Unk_04() = 0; virtual void Unk_05() = 0; virtual void Unk_06() = 0; virtual void Unk_07() = 0;
    virtual void Unk_08() = 0; virtual void Unk_09() = 0; virtual void Unk_10() = 0; virtual void Unk_11() = 0;
    virtual void Unk_12() = 0; virtual void Unk_13() = 0; virtual void Unk_14() = 0; virtual void Unk_15() = 0;
    virtual void Unk_16() = 0; virtual void Unk_17() = 0; virtual void Unk_18() = 0; virtual void Unk_19() = 0;
    virtual void Unk_20() = 0; virtual void Unk_21() = 0; virtual void Unk_22() = 0; virtual void Unk_23() = 0;
    virtual void UnloadMovie(const char* pchName) = 0; // slot 24 (+0xc0) guess
};

extern IMovieMediaSystem* g_pMovieMediaSystem; // src: guess - client.dll:0x111bc30

struct CVideoAudioController {
    void SetVolume(float flVolume); // src: client.dll:0xbb2770
};

class CPanoramaVideoPlayer : public CRefCounted1<IVideoPlayer> {
public:
    uint64_t m_Reserved18[4];            // +0x18..+0x37
    CVideoAudioController m_AudioCtrl;   // +0x38
};
static_assert(offsetof(CPanoramaVideoPlayer, m_AudioCtrl) == 0x38, "m_AudioCtrl offset");

struct CMovieUtlBuffer {
    void* m_pMemory;        // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0c
    int32_t m_nGet;         // +0x10
    int32_t m_nPut;         // +0x14
    uint8_t m_nError;       // +0x18
    uint8_t m_nFlags;       // +0x19
    uint8_t m_nReserved;    // +0x1a
    int32_t m_nTab;         // +0x1c
    int32_t m_nMaxPut;      // +0x20
    int32_t m_nOffset;      // +0x24
    void* m_GetOverflowFunc;// +0x28
    void* m_PutOverflowFunc;// +0x30
    uint8_t m_bBigEndian;   // +0x38 (CByteswap)
    uint8_t m_bSwapBytes;   // +0x39

    const char* Detach(); // src: client.dll:0xc105c0
};
static_assert(sizeof(CMovieUtlBuffer) == 0x40, "CMovieUtlBuffer size");

class CMoviePanel : public CPanel2D {
public:
    void OnMovieDataLoaded(void* pArg1, int nArg2, bool bUnload); // src: guess - client.dll:0xb5ac30

    CSmartPtr<CPanoramaVideoPlayer> m_pVideoPlayer; // +0x20
    bool m_bPausedOnHide;                           // +0x28
    bool m_bField29;                                // +0x29
    CMovieUtlBuffer m_bufMovie;                     // +0x30
    void* m_pMovieFile;                             // +0x70
    int32_t m_nAutoPlay;                            // +0x78
    bool m_bRepeat;                                 // +0x7c
    bool m_bMuted;                                  // +0x7d
    float m_flVolume;                               // +0x80
    uint32_t m_nField84;                            // +0x84
};
static_assert(sizeof(CMoviePanel) == 0x88, "CMoviePanel size");

// client.dll:0xb5ac30 (333 B)
void CMoviePanel::OnMovieDataLoaded(void* pArg1, int nArg2, bool bUnload) {
    m_pMovieFile = nullptr;
    if (!m_pVideoPlayer->LoadFromBuffer(m_bufMovie.m_pMemory, m_bufMovie.m_nPut)) {
        m_pVideoPlayer = nullptr;
        return;
    }

    if (bUnload) {
        g_pMovieMediaSystem->UnloadMovie(m_bufMovie.Detach());
    }

    if (!m_pVideoPlayer.GetObject()) {
        return;
    }

    m_pVideoPlayer->SetRepeat(m_bRepeat);
    if (m_pVideoPlayer.GetObject()) {
        m_pVideoPlayer->m_AudioCtrl.SetVolume(m_bMuted ? 0.0f : m_flVolume);
    }

    int nHeight = static_cast<int>(m_pPanel->GetActualRenderHeight());
    if (m_pVideoPlayer.GetObject()) {
        m_pVideoPlayer->SetHeight(nHeight);
    }

    if (m_nAutoPlay == 1) {
        if (m_pPanel->BReadyForDisplay()) {
            m_pVideoPlayer->Play();
        } else {
            m_pVideoPlayer->Pause();
            m_bPausedOnHide = true;
        }
    }

    m_pPanel->FirePanelLoadedEvent();
}

} // namespace panorama
