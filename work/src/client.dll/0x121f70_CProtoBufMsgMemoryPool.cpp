// src: RTTI (.?AV?$CProtoBufMsgMemoryPool@VCMsgGCStorePurchaseCancelResponse@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCStorePurchaseFinalize@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCItemEditorReleaseReservationResponse@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCToClientUpdateConsoleCommands@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCItemEditorReserveItemDef@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgClientToGCUnpackBundleResponse@@@GCSDK@@)
// Reconstructed Source 2 GCSDK::CProtoBufMsgMemoryPool<T>::Alloc() across 6 protobuf 3.5.1 message layouts
// (client.dll: 0x121f70 87B, 0x6d4f30 92B, 0x121bd0 94B, 0x6612a0 101B, 0x6d4b70 104B, 0x1221d0 108B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize); // slot 1 (+0x08)
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

extern void InitDefaults_CMsg(); // src: client.dll:0x32dce0
extern void* fixed_address_empty_string; // src: client.dll:0x1115c10

struct HasBits1 {
    uint32_t m_Bits[1];
    HasBits1() { ::memset(m_Bits, 0, sizeof(m_Bits)); }
};

struct ArenaStringPtr {
    void* m_pPtr;
    void UnsafeSetDefault(void* pDefault) { m_pPtr = pDefault; }
};

struct RepeatedPtrFieldRaw {
    void* m_pArena;
    int32_t m_nCurrentSize;
    int32_t m_nTotalSize;
    void* m_pRep;

    RepeatedPtrFieldRaw() : m_pArena(nullptr), m_nCurrentSize(0), m_nTotalSize(0), m_pRep(nullptr) {}
};
static_assert(sizeof(RepeatedPtrFieldRaw) == 0x18, "RepeatedPtrFieldRaw size");

class CProtoMsg32_U32;
class CProtoMsg32_U32Bool;
class CProtoMsg32_U64;
class CProtoMsg40_StrU32;
class CProtoMsg48_RepPtr;
class CProtoMsg64_RepPtrU64U32;

extern CProtoMsg32_U32 s_Default_U32;
extern CProtoMsg32_U32Bool s_Default_U32Bool;
extern CProtoMsg32_U64 s_Default_U64;
extern CProtoMsg40_StrU32 s_Default_StrU32;
extern CProtoMsg48_RepPtr s_Default_RepPtr;
extern CProtoMsg64_RepPtrU64U32 s_Default_RepPtrU64U32;

// 0x121f70 (87 B): 0x20-byte message with uint32_t + cached_size
class CProtoMsg32_U32 {
public:
    virtual ~CProtoMsg32_U32();
    void* m_pInternalMetadata;
    HasBits1 m_HasBits;
    uint32_t m_nValue;
    mutable int32_t m_nCachedSize;

    CProtoMsg32_U32() : m_pInternalMetadata(nullptr), m_HasBits() {
        if (this != &s_Default_U32) {
            InitDefaults_CMsg();
        }
        m_nValue = 0;
        m_nCachedSize = 0;
    }
};
static_assert(sizeof(CProtoMsg32_U32) == 0x20, "CProtoMsg32_U32 size");

// 0x6d4f30 (92 B): 0x20-byte message with uint32_t + cached_size + bool
class CProtoMsg32_U32Bool {
public:
    virtual ~CProtoMsg32_U32Bool();
    void* m_pInternalMetadata;
    HasBits1 m_HasBits;
    uint32_t m_nValue;
    mutable int32_t m_nCachedSize;
    bool m_bFlag;

    CProtoMsg32_U32Bool() : m_pInternalMetadata(nullptr), m_HasBits() {
        if (this != &s_Default_U32Bool) {
            InitDefaults_CMsg();
        }
        m_nValue = 0;
        m_nCachedSize = 0;
        m_bFlag = false;
    }
};
static_assert(sizeof(CProtoMsg32_U32Bool) == 0x20, "CProtoMsg32_U32Bool size");

// 0x121bd0 (94 B): 0x20-byte message with cached_size + uint64_t
class CProtoMsg32_U64 {
public:
    virtual ~CProtoMsg32_U64();
    void* m_pInternalMetadata;
    HasBits1 m_HasBits;
    mutable int32_t m_nCachedSize;
    uint64_t m_ullValue;

    CProtoMsg32_U64() : m_pInternalMetadata(nullptr), m_HasBits() {
        if (this != &s_Default_U64) {
            InitDefaults_CMsg();
        }
        m_nCachedSize = 0;
        m_ullValue = 0;
    }
};
static_assert(sizeof(CProtoMsg32_U64) == 0x20, "CProtoMsg32_U64 size");

// 0x6d4b70 (104 B): 0x28-byte message with cached_size + ArenaStringPtr + uint32_t
class CProtoMsg40_StrU32 {
public:
    virtual ~CProtoMsg40_StrU32();
    void* m_pInternalMetadata;
    HasBits1 m_HasBits;
    mutable int32_t m_nCachedSize;
    ArenaStringPtr m_strValue;
    uint32_t m_nValue;

    CProtoMsg40_StrU32() : m_pInternalMetadata(nullptr), m_HasBits() {
        if (this != &s_Default_StrU32) {
            InitDefaults_CMsg();
        }
        m_nCachedSize = 0;
        m_strValue.UnsafeSetDefault(&fixed_address_empty_string);
        m_nValue = 0;
    }
};
static_assert(sizeof(CProtoMsg40_StrU32) == 0x28, "CProtoMsg40_StrU32 size");

// 0x6612a0 (101 B): 0x30-byte message with RepeatedPtrField (0x18 B) + cached_size
class CProtoMsg48_RepPtr {
public:
    virtual ~CProtoMsg48_RepPtr();
    void* m_pInternalMetadata;
    HasBits1 m_HasBits;
    mutable int32_t m_nCachedSize;
    RepeatedPtrFieldRaw m_vecItems;

    CProtoMsg48_RepPtr() : m_pInternalMetadata(nullptr), m_HasBits(), m_vecItems() {
        if (this != &s_Default_RepPtr) {
            InitDefaults_CMsg();
        }
        m_nCachedSize = 0;
    }
};
static_assert(sizeof(CProtoMsg48_RepPtr) == 0x30, "CProtoMsg48_RepPtr size");

// 0x1221d0 (108 B): 0x40-byte message with RepeatedPtrField + ptr + uint32_t + cached_size
class CProtoMsg64_RepPtrU64U32 {
public:
    virtual ~CProtoMsg64_RepPtrU64U32();
    void* m_pInternalMetadata;
    HasBits1 m_HasBits;
    mutable int32_t m_nCachedSize;
    RepeatedPtrFieldRaw m_vecItems;
    void* m_pExtra;
    uint32_t m_nValue;

    CProtoMsg64_RepPtrU64U32() : m_pInternalMetadata(nullptr), m_HasBits(), m_vecItems(), m_pExtra(nullptr) {
        if (this != &s_Default_RepPtrU64U32) {
            InitDefaults_CMsg();
        }
        m_nCachedSize = 0;
        m_nValue = 0;
    }
};
static_assert(sizeof(CProtoMsg64_RepPtrU64U32) == 0x40, "CProtoMsg64_RepPtrU64U32 size");

namespace GCSDK {

class IProtoBufMsgMemoryPool {
public:
    virtual void* Alloc() = 0;
};

template <typename T>
class CProtoBufMsgMemoryPool : public IProtoBufMsgMemoryPool {
public:
    virtual void* Alloc() override {
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        return ::new (pMem) T();
    }
};

template class CProtoBufMsgMemoryPool<CProtoMsg32_U32>;
template class CProtoBufMsgMemoryPool<CProtoMsg32_U32Bool>;
template class CProtoBufMsgMemoryPool<CProtoMsg32_U64>;
template class CProtoBufMsgMemoryPool<CProtoMsg40_StrU32>;
template class CProtoBufMsgMemoryPool<CProtoMsg48_RepPtr>;
template class CProtoBufMsgMemoryPool<CProtoMsg64_RepPtrU64U32>;

} // namespace GCSDK
