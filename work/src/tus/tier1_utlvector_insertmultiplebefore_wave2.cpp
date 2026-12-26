// src: public Source SDK tier1/utlvector.h CUtlVector<T, A>::InsertMultipleBefore(int elem, int num)
// Verified out-of-line instantiations across host.dll, server.dll, and client.dll.
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/utlvector.h"

struct Vec3DefaultData { float m_x, m_y, m_z; };
struct QuatDefaultData { float m_x, m_y, m_z, m_w; };
extern Vec3DefaultData g_vecOriginDefault;
extern QuatDefaultData g_quatIdentityDefault;

struct CUtlVec3Init {
    Vec3DefaultData m_vValue;
    CUtlVec3Init() : m_vValue(g_vecOriginDefault) {}
};
struct CUtlQuatInit {
    QuatDefaultData m_qValue;
    CUtlQuatInit() : m_qValue(g_quatIdentityDefault) {}
};

// --- 1. Trivial element types (20 open funcs across server.dll & client.dll) ---
// src: guess - trivial-ctor CUtlVector element layouts for InsertMultipleBefore (1..384 B)
struct CUtlElemTrivial1   { uint8_t  m_nValue; };
struct CUtlElemTrivial12  { uint32_t m_aWords[3]; };
struct CUtlElemTrivial16  { uint64_t m_aWords[2]; };
struct CUtlElemTrivial20  { uint32_t m_aWords[5]; };
struct CUtlElemTrivial24  { uint64_t m_aWords[3]; };
struct CUtlElemTrivial36  { uint32_t m_aWords[9]; };
struct CUtlElemTrivial40  { uint64_t m_aWords[5]; };
struct CUtlElemTrivial48  { uint64_t m_aWords[6]; };
struct CUtlElemTrivial72  { uint64_t m_aWords[9]; };
struct CUtlElemTrivial80  { uint64_t m_aWords[10]; };
struct CUtlElemTrivial384 { uint64_t m_aWords[48]; };

// --- 2. Out-of-line constructor element types (7 open funcs across server.dll & client.dll) ---
// src: guess - element types with out-of-line default constructors (64..224 B)
struct CUtlElemOol64  { uint64_t m_aWords[8];  CUtlElemOol64();  };
struct CUtlElemOol80  { uint64_t m_aWords[10]; CUtlElemOol80();  };
struct CUtlElemOol88  { uint64_t m_aWords[11]; CUtlElemOol88();  };
struct CUtlElemOol96  { uint64_t m_aWords[12]; CUtlElemOol96();  };
struct CUtlElemOol176 { uint64_t m_aWords[22]; CUtlElemOol176(); };
struct CUtlElemOol224 { uint64_t m_aWords[28]; CUtlElemOol224(); };

// --- 3. Inline-constructed element types (host.dll, server.dll, client.dll) ---
// src: guess - 2-byte invalid-handle/symbol entry (server.dll:0x201ab0, client.dll:0x6b4d10)
struct CUtlInvalidU16Entry {
    uint16_t m_nHandle;
    CUtlInvalidU16Entry() : m_nHandle(0xFFFFu) {}
};
static_assert(sizeof(CUtlInvalidU16Entry) == 2, "CUtlInvalidU16Entry size");

// src: guess - 4-byte zero-initialized entry (host.dll:0x1e3600, server.dll:0x0c6ae0)
struct CUtlZeroU32Entry {
    uint32_t m_nValue;
    CUtlZeroU32Entry() : m_nValue(0) {}
};
static_assert(sizeof(CUtlZeroU32Entry) == 4, "CUtlZeroU32Entry size");

// src: guess - 4-byte invalid-index/handle entry (server.dll:0x20ebc0, client.dll:0x0eccc0)
struct CUtlInvalidIndexEntry {
    int32_t m_nIndex;
    CUtlInvalidIndexEntry() : m_nIndex(-1) {}
};
static_assert(sizeof(CUtlInvalidIndexEntry) == 4, "CUtlInvalidIndexEntry size");

// src: guess - 8-byte byte+dword zero-initialized entry (server.dll:0x201c00, client.dll:0x1caf20)
struct CUtlFlaggedIndexEntry {
    uint8_t m_nFlag;
    uint32_t m_nValue;
    CUtlFlaggedIndexEntry() : m_nFlag(0), m_nValue(0) {}
};
static_assert(sizeof(CUtlFlaggedIndexEntry) == 8, "CUtlFlaggedIndexEntry size");

// src: guess - 8-byte word+byte+dword zero-initialized entry (server.dll:0x201d50, client.dll:0x1cb070)
struct CUtlTypedFlagIndexEntry {
    uint16_t m_nType;
    uint8_t m_nFlag;
    uint32_t m_nValue;
    CUtlTypedFlagIndexEntry() : m_nType(0), m_nFlag(0), m_nValue(0) {}
};
static_assert(sizeof(CUtlTypedFlagIndexEntry) == 8, "CUtlTypedFlagIndexEntry size");

// src: guess - 8-byte word+dword zero-initialized entry (server.dll:0x201ea0, client.dll:0x1cb1c0)
struct CUtlWordIndexEntry {
    uint16_t m_nType;
    uint32_t m_nValue;
    CUtlWordIndexEntry() : m_nType(0), m_nValue(0) {}
};
static_assert(sizeof(CUtlWordIndexEntry) == 8, "CUtlWordIndexEntry size");

// src: guess - 12-byte handle pair + count entry (server.dll:0x0c39f0)
struct CUtlHandlePairCountEntry {
    int32_t m_nFirst;
    int32_t m_nSecond;
    int32_t m_nCount;
    CUtlHandlePairCountEntry() : m_nFirst(-1), m_nSecond(-1), m_nCount(1) {}
};
static_assert(sizeof(CUtlHandlePairCountEntry) == 12, "CUtlHandlePairCountEntry size");

// src: guess - 12-byte dual-dword + word zero-initialized entry (client.dll:0x0ece10)
struct CUtlPairWord12Entry {
    uint32_t m_nFirst;
    uint32_t m_nSecond;
    uint16_t m_nFlags;
    CUtlPairWord12Entry() : m_nFirst(0), m_nSecond(0), m_nFlags(0) {}
};
static_assert(sizeof(CUtlPairWord12Entry) == 12, "CUtlPairWord12Entry size");

// src: guess - 16-byte dual zero qword entry (host.dll:0x1e3be0)
struct CUtlZeroPairQ64Entry {
    uint64_t m_nFirst;
    uint64_t m_nSecond;
    CUtlZeroPairQ64Entry() : m_nFirst(0), m_nSecond(0) {}
};
static_assert(sizeof(CUtlZeroPairQ64Entry) == 16, "CUtlZeroPairQ64Entry size");

// src: guess - 16-byte dual invalid int64 entry (host.dll:0x1e7650, server.dll:0xba1dc0, client.dll:0xaf0e40)
struct CUtlInvalidPairI64Entry {
    int64_t m_nFirst;
    int64_t m_nSecond;
    CUtlInvalidPairI64Entry() : m_nFirst(-1), m_nSecond(-1) {}
};
static_assert(sizeof(CUtlInvalidPairI64Entry) == 16, "CUtlInvalidPairI64Entry size");

// src: guess - 16-byte tag+word+ptr zero-initialized entry (client.dll:0x0c2c20)
struct CUtlTagWordPtr16Entry {
    uint32_t m_nTag;
    uint16_t m_nFlags;
    uint64_t m_pData;
    CUtlTagWordPtr16Entry() : m_nTag(0), m_nFlags(0), m_pData(0) {}
};
static_assert(sizeof(CUtlTagWordPtr16Entry) == 16, "CUtlTagWordPtr16Entry size");

// src: guess - 16-byte state+count+ptr entry (client.dll:0x129bd0)
struct CUtlCountedPtr16Entry {
    uint32_t m_nState;
    uint32_t m_nCount;
    uint64_t m_pData;
    CUtlCountedPtr16Entry() : m_nState(0), m_nCount(1), m_pData(0) {}
};
static_assert(sizeof(CUtlCountedPtr16Entry) == 16, "CUtlCountedPtr16Entry size");

// src: RTTI .?AUprevent_interaction_t@@ (server.dll:0xf15a70; InsertMultipleBefore server.dll:0x8274a0, client.dll:0x8531d0)
struct prevent_interaction_t {
    virtual ~prevent_interaction_t();
    int32_t m_nHandle;
    prevent_interaction_t() : m_nHandle(-1) {}
};
static_assert(sizeof(prevent_interaction_t) == 16, "prevent_interaction_t size");

// src: guess - 24-byte nested CUtlVector entry (host.dll:0x1ea8e0, server.dll:0x0c5520, client.dll:0x08e500)
struct CUtlNestedVec24Entry {
    CUtlVector<void*> m_vecItems;
};
static_assert(sizeof(CUtlNestedVec24Entry) == 24, "CUtlNestedVec24Entry size");

// src: guess - 32-byte middle-pair zero-initialized entry (client.dll:0x08e660)
struct CUtlMidPair32Entry {
    uint64_t m_nHeader;
    uint64_t m_nFirst;
    uint64_t m_nSecond;
    uint64_t m_nMeta;
    CUtlMidPair32Entry() : m_nFirst(0), m_nSecond(0) {}
};
static_assert(sizeof(CUtlMidPair32Entry) == 32, "CUtlMidPair32Entry size");

// src: guess - 32-byte keyed nested-vector layout entry (server.dll:0x208a00, client.dll:0x6b82b0)
struct CUtlKeyedVec32Entry {
    uint64_t m_nKey;
    int32_t m_nSize;
    int32_t m_nMeta;
    void* m_pMem;
    uint64_t m_nAllocGrow;
    CUtlKeyedVec32Entry() : m_nSize(0), m_pMem(nullptr), m_nAllocGrow(0) {}
};
static_assert(sizeof(CUtlKeyedVec32Entry) == 32, "CUtlKeyedVec32Entry size");

// src: guess - 32-byte indexed pair + two qwords zero-initialized entry (server.dll:0x2026e0, client.dll:0x6b5130)
struct CUtlSpanData32Entry {
    uint32_t m_nHeader;
    uint32_t m_nStart;
    uint32_t m_nCount;
    uint32_t m_nReserved;
    uint64_t m_pData;
    uint64_t m_nAllocGrow;
    CUtlSpanData32Entry() : m_nStart(0), m_nCount(0), m_pData(0), m_nAllocGrow(0) {}
};
static_assert(sizeof(CUtlSpanData32Entry) == 32, "CUtlSpanData32Entry size");

// src: guess - 32-byte multi-flag + pointer zero-initialized entry (server.dll:0x205040)
struct CUtlFlaggedRecord32Entry {
    uint8_t m_bActive;
    uint32_t m_nKind;
    uint8_t m_bReady;
    uint8_t m_nStateA;
    uint16_t m_nStateB;
    uint32_t m_nStateC;
    uint8_t m_bDirty;
    void* m_pOwner;
    CUtlFlaggedRecord32Entry() : m_bActive(0), m_nKind(0), m_bReady(0), m_bDirty(0), m_pOwner(nullptr) {}
};
static_assert(sizeof(CUtlFlaggedRecord32Entry) == 32, "CUtlFlaggedRecord32Entry size");

// src: guess - 40-byte dual-dword + nested CUtlVector entry (server.dll:0x2041d0)
struct CUtlRangeVec40Entry {
    uint32_t m_nKey;
    uint32_t m_nMin;
    uint32_t m_nMax;
    uint32_t m_nGroup;
    CUtlVector<void*> m_vecItems;
    CUtlRangeVec40Entry() : m_nMin(0), m_nMax(0) {}
};
static_assert(sizeof(CUtlRangeVec40Entry) == 40, "CUtlRangeVec40Entry size");

// src: guess - 40-byte id + handle + Vector + Quaternion transform entry (server.dll:0xba50e0)
struct CUtlTransform40Entry {
    uint64_t m_nId;
    int32_t m_nIndex;
    CUtlVec3Init m_vPos;
    CUtlQuatInit m_qRot;
    CUtlTransform40Entry() : m_nId(0), m_nIndex(-1) {}
};
static_assert(sizeof(CUtlTransform40Entry) == 40, "CUtlTransform40Entry size");

// src: guess - 48-byte two-qword + 28-byte zeroed record entry (server.dll:0xbcdd50, client.dll:0xbe4230)
struct CUtlRecord48ZeroEntry {
    uint64_t m_nFirst;
    uint64_t m_nSecond;
    uint8_t m_aBody[28];
    uint32_t m_nFlags;
    CUtlRecord48ZeroEntry() : m_nFirst(0), m_nSecond(0) {
        memset(m_aBody, 0, sizeof(m_aBody));
    }
};
static_assert(sizeof(CUtlRecord48ZeroEntry) == 48, "CUtlRecord48ZeroEntry size");

// src: guess - 60/116/172-byte 4-byte-alignment-checked fixed buffer entries (server.dll:0xa50090, 0xa50370, 0xa501f0)
struct CUtlAligned60Entry {
    int32_t m_nHeader;
    uint32_t m_aBody[14];
    CUtlAligned60Entry() : m_nHeader(0) {
        if ((reinterpret_cast<uintptr_t>(this) & 3u) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
    }
};
static_assert(sizeof(CUtlAligned60Entry) == 60, "CUtlAligned60Entry size");

struct CUtlAligned116Entry {
    int32_t m_nHeader;
    uint32_t m_aBody[28];
    CUtlAligned116Entry() : m_nHeader(0) {
        if ((reinterpret_cast<uintptr_t>(this) & 3u) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
    }
};
static_assert(sizeof(CUtlAligned116Entry) == 116, "CUtlAligned116Entry size");

struct CUtlAligned172Entry {
    int32_t m_nHeader;
    uint32_t m_aBody[42];
    CUtlAligned172Entry() : m_nHeader(0) {
        if ((reinterpret_cast<uintptr_t>(this) & 3u) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
    }
};
static_assert(sizeof(CUtlAligned172Entry) == 172, "CUtlAligned172Entry size");

// src: guess - 72-byte triple nested CUtlVector entry (server.dll:0x202830, client.dll:0x6b5280)
struct CUtlTripleVec72Entry {
    CUtlVector<void*> m_vecA;
    CUtlVector<void*> m_vecB;
    CUtlVector<void*> m_vecC;
};
static_assert(sizeof(CUtlTripleVec72Entry) == 72, "CUtlTripleVec72Entry size");

// src: guess - 80-byte zeroed-tail + InitEntry() record (server.dll:0x778640, client.dll:0x72fb50)
struct CUtlInitRecord80Entry {
    uint64_t m_aHead[6];
    uint64_t m_nField0;
    uint64_t m_nField1;
    uint64_t m_nField2;
    uint16_t m_nFlags;
    void InitEntry();
    CUtlInitRecord80Entry() : m_nField0(0), m_nField1(0), m_nField2(0), m_nFlags(0) { InitEntry(); }
};
static_assert(sizeof(CUtlInitRecord80Entry) == 80, "CUtlInitRecord80Entry size");

// src: guess - 128-byte flagged quad-vector entry (server.dll:0x22ff50)
struct CUtlQuadVec128Entry {
    uint8_t m_bEnabled;
    uint64_t m_nTag0;
    uint64_t m_nTag1;
    CUtlVector<void*> m_vecA;
    CUtlVector<void*> m_vecB;
    uint64_t m_nTag2;
    CUtlVector<void*> m_vecC;
    CUtlVector<void*> m_vecD;
    CUtlQuadVec128Entry() : m_bEnabled(0) {}
};
static_assert(sizeof(CUtlQuadVec128Entry) == 128, "CUtlQuadVec128Entry size");

// src: guess - 152-byte transform + quad-vector entry (server.dll:0xbce150, client.dll:0xbe43b0)
struct CUtlTransformQuadVec152Entry {
    uint64_t m_nKey0;
    uint64_t m_nKey1;
    CUtlVec3Init m_vPos0;
    CUtlVec3Init m_vPos1;
    CUtlVector<void*> m_vecA;
    CUtlVector<void*> m_vecB;
    CUtlVector<void*> m_vecC;
    CUtlVector<void*> m_vecD;
    CUtlVec3Init m_vPos2;
    CUtlTransformQuadVec152Entry() : m_nKey0(0), m_nKey1(0) {}
};
static_assert(sizeof(CUtlTransformQuadVec152Entry) == 152, "CUtlTransformQuadVec152Entry size");

// src: guess - 184-byte handles + zero slots + out-of-line sub-object at +0x48 (server.dll:0xa586b0, client.dll:0x94bc40)
struct CUtlOolSubObj112 {
    uint64_t m_aWords[14];
    CUtlOolSubObj112();
};
static_assert(sizeof(CUtlOolSubObj112) == 0x70, "CUtlOolSubObj112 size");

struct CUtlOolRecord184Entry {
    int32_t m_nKey;
    int32_t m_nIdx0;
    int32_t m_nIdx1;
    int32_t m_nIdx2;
    int32_t m_nIdx3;
    int32_t m_nMeta0;
    uint64_t m_nMeta1;
    uint64_t m_nSlot0;
    uint64_t m_nSlot1;
    uint64_t m_nSlot2;
    uint64_t m_nMeta2;
    uint64_t m_nMeta3;
    CUtlOolSubObj112 m_SubObj;
    CUtlOolRecord184Entry()
        : m_nIdx0(-1), m_nIdx1(-1), m_nIdx2(-1), m_nIdx3(-1)
        , m_nSlot0(0), m_nSlot1(0), m_nSlot2(0) {}
};
static_assert(offsetof(CUtlOolRecord184Entry, m_SubObj) == 0x48, "m_SubObj");
static_assert(sizeof(CUtlOolRecord184Entry) == 184, "CUtlOolRecord184Entry size");

#define INST_IMB(T) template int CUtlVector<T>::InsertMultipleBefore(int, int);

INST_IMB(CUtlElemTrivial1)
INST_IMB(CUtlElemTrivial12)
INST_IMB(CUtlElemTrivial16)
INST_IMB(CUtlElemTrivial20)
INST_IMB(CUtlElemTrivial24)
INST_IMB(CUtlElemTrivial36)
INST_IMB(CUtlElemTrivial40)
INST_IMB(CUtlElemTrivial48)
INST_IMB(CUtlElemTrivial72)
INST_IMB(CUtlElemTrivial80)
INST_IMB(CUtlElemTrivial384)
INST_IMB(CUtlElemOol64)
INST_IMB(CUtlElemOol80)
INST_IMB(CUtlElemOol88)
INST_IMB(CUtlElemOol96)
INST_IMB(CUtlElemOol176)
INST_IMB(CUtlElemOol224)
INST_IMB(CUtlInvalidU16Entry)
INST_IMB(CUtlZeroU32Entry)
INST_IMB(CUtlInvalidIndexEntry)
INST_IMB(CUtlFlaggedIndexEntry)
INST_IMB(CUtlTypedFlagIndexEntry)
INST_IMB(CUtlWordIndexEntry)
INST_IMB(CUtlHandlePairCountEntry)
INST_IMB(CUtlPairWord12Entry)
INST_IMB(CUtlZeroPairQ64Entry)
INST_IMB(CUtlInvalidPairI64Entry)
INST_IMB(CUtlTagWordPtr16Entry)
INST_IMB(CUtlCountedPtr16Entry)
INST_IMB(prevent_interaction_t)
INST_IMB(CUtlNestedVec24Entry)
INST_IMB(CUtlMidPair32Entry)
INST_IMB(CUtlKeyedVec32Entry)
INST_IMB(CUtlSpanData32Entry)
INST_IMB(CUtlFlaggedRecord32Entry)
INST_IMB(CUtlRangeVec40Entry)
INST_IMB(CUtlTransform40Entry)
INST_IMB(CUtlRecord48ZeroEntry)
INST_IMB(CUtlAligned60Entry)
INST_IMB(CUtlAligned116Entry)
INST_IMB(CUtlAligned172Entry)
INST_IMB(CUtlTripleVec72Entry)
INST_IMB(CUtlInitRecord80Entry)
INST_IMB(CUtlQuadVec128Entry)
INST_IMB(CUtlTransformQuadVec152Entry)
INST_IMB(CUtlOolRecord184Entry)
