// src: RTTI (.?AVCMoviePanel@panorama@@ in client.dll, vtable 0xccf3e0),
//      CSmartPtr<CPanoramaVideoPlayer> from 0xb5a0f0_CMoviePanel_GetVideoPlayer.cpp.
// Reconstructed panorama::CMoviePanel::~CMoviePanel / scalar deleting dtor (client.dll:0xb55e80, 319 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/w252_refcount.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier0_memalloc.h"

class IVideoPlayer {
public:
    virtual ~IVideoPlayer() {}
};

namespace panorama {

class IUIFileSystem {
public:
    virtual void Unk_00() = 0;
    virtual void Unk_01() = 0;
    virtual void Close(void* pFile) = 0; // slot 2 (+0x10) guess: closes movie file handle
};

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

class CPanoramaVideoPlayer : public CRefCounted1<IVideoPlayer> {
};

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

    const char* String() const; // src: client.dll:0xc105c0

    ~CMovieUtlBuffer() {
        if ((static_cast<uint32_t>(m_nGrowSize) & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};
static_assert(sizeof(CMovieUtlBuffer) == 0x40, "CMovieUtlBuffer size");

class CMoviePanel : public CPanel2D {
public:
    ~CMoviePanel() override;

    CSmartPtr<CPanoramaVideoPlayer> m_pVideoPlayer; // +0x20
    uint64_t m_nField28;                            // +0x28
    CMovieUtlBuffer m_bufMovie;                     // +0x30
    void* m_pMovieFile;                             // +0x70
    uint64_t m_nField78;                            // +0x78
    float m_flVolume;                               // +0x80
    uint32_t m_nField84;                            // +0x84
};
static_assert(sizeof(CMoviePanel) == 0x88, "CMoviePanel size");

// client.dll:0xb55e80 (319 B)
CMoviePanel::~CMoviePanel() {
    if (m_pMovieFile != nullptr) {
        UIEngine()->UIFileSystem()->Close(m_pMovieFile);
    }
    if (m_bufMovie.m_pMemory != nullptr) {
        g_pMovieMediaSystem->UnloadMovie(m_bufMovie.String());
    }
    m_pVideoPlayer = nullptr;
}

} // namespace panorama
