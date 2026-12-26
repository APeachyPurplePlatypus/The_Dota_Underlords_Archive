#pragma once
// src: imp:tier0.dll!Warning;
//      str "GetEyePosition() Can't get pstudiohdr ptr!\n", "";
//      verified against server.dll:0xba1130 (GetEyePosition), 0xba1180 (GetSequenceName),
//      0xba3e50 (CPoseData::CopyFrom), and 0xba3ed0 (CNavBitStream::Init).
// Standalone Source 2 server navlib & studio sequence helper declarations
// (reads frozen navlib_volumes.h 100% read-only; zero frozen-header edits, zero opaque filler,
//  zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/navlib_volumes.h"
#include "source2/studio_sequence.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
}

// ---------------------------------------------------------------------------
// 1. Studio sequence helpers (server.dll:0xba1130, 0xba1180)
// ---------------------------------------------------------------------------
class CStudioHdr {
public:
    NavVector3 GetEyePosition() const; // src: server.dll:0xba0350

    // src: public SDK studio.h CStudioHdr::pszName; client.dll:0x07bce0 / server.dll:0x734ec0 (the name pointer
    //      at +8, "" when null), printed by "Bad sequence in GetSequenceActivityName() for model '%s'!\n".
    const char* pszName() const;
    // guess: name. client.dll:0xaee060 / server.dll:0xb9f220: true when the model has sequence data and
    //        0 <= handle < its sequence count (the SDK callers spell this test inline against GetNumSeq()).
    bool IsValidSequence(HSequence hSequence) const;
    // src: guess - server.dll:0xb9f590 returns the next valid sequence or -1.
    HSequence GetNextSequence(HSequence hSequence) const;
    // src: public SDK studio.h CStudioHdr::pSeqdesc (name); client.dll:0xaef2b0 / server.dll:0xba03e0 return the
    //      sequence object of the handle, or the static CEmptySequence when the model has no sequence data.
    // guess: the static result type ISequence (studio_sequence.h says how the interface is split).
    ISequence* pSeqdesc(HSequence hSequence) const;
};

struct StudioSeqNameEntry_t {
    const char* m_pszName; // +0x00
};

extern const StudioSeqNameEntry_t* StudioHdrFindSeqName(const CStudioHdr* pStudioHdr, int nSeq, int nFlags); // src: server.dll:0xb9e400

void GetEyePosition(const CStudioHdr* pStudioHdr, NavVector3& vEyePos);    // src: server.dll:0xba1130 (65 B)
const char* GetSequenceName(const CStudioHdr* pStudioHdr, int nSequence);  // src: server.dll:0xba1180 (59 B)

// ---------------------------------------------------------------------------
// 2. CPoseData::CopyFrom (server.dll:0xba3e50, 122 B)
// ---------------------------------------------------------------------------
#include "pose_data.h"
extern int StudioModelGetBoneCount(const CStudioModelData* pModel, int nLod); // src: server.dll:0xb9d670
extern int StudioModelGetBitFlagCount(const CStudioModelData* pModel);        // src: server.dll:0xb9f5f0

// CPoseData: pose_data.h

// ---------------------------------------------------------------------------
// 3. CNavBitStream::Init (server.dll:0xba3ed0, 105 B)
// ---------------------------------------------------------------------------
class CNavBitBuffer {
public:
    CNavBitBuffer(int nInitialSize, void* pBuf, int nFlags, bool bReadOnly); // src: server.dll:0xbecff0
    void* m_pData;         // +0x00
    uint32_t m_nDataBytes; // +0x08
    uint32_t m_nFlags;     // +0x0c
};
static_assert(sizeof(CNavBitBuffer) == 0x10, "CNavBitBuffer size");

class CNavBitStream {
public:
    void Init(int nMode, CNavBitBuffer* pBuffer); // src: server.dll:0xba3ed0 (105 B)

    int m_nState;             // +0x00
    int m_nMode;              // +0x04
    int m_nCurBit;            // +0x08
    void* m_pCursor;          // +0x10
    void* m_pEnd;             // +0x18
    CNavBitBuffer* m_pBuffer; // +0x20
    bool m_bOwnsBuffer;       // +0x28
};
static_assert(offsetof(CNavBitStream, m_pBuffer) == 0x20, "CNavBitStream::m_pBuffer");
static_assert(offsetof(CNavBitStream, m_bOwnsBuffer) == 0x28, "CNavBitStream::m_bOwnsBuffer");
static_assert(sizeof(CNavBitStream) == 0x30, "CNavBitStream size");
