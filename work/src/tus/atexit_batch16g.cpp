// src: batch 16g - CUtlHashMap (2x290 B) and ProtoMsg (332 B) exact polish
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

extern void operator delete(void* pMem, size_t nSize) noexcept;

// ---- 1. client.dll:0xc77490 / server.dll:0xc3a2e0 (2x290 B CHAININFO) ----
// src: guess - global CUtlHashMap<Key, IVirtDel*> atexit destructor
struct IVirtDel16g {
    virtual ~IVirtDel16g() = default;
};

struct CHashNode24_16g {
    uint64_t m_Key;       // +0x00
    IVirtDel16g* m_Value; // +0x08
    int32_t m_iNext;      // +0x10
    int32_t m_Reserved14; // +0x14
};
static_assert(sizeof(CHashNode24_16g) == 0x18, "CHashNode24_16g size");

template <typename T>
struct CUtlMem16g {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    uint32_t m_nGrowSize;       // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CBitVec16g {
    int32_t m_numBits; // +0x00
    int32_t m_numInts; // +0x04
    uint32_t* m_pInts; // +0x08
    uint64_t m_InlineBits; // +0x10

    void Resize(int32_t nBits, bool bCopy); // client:0x0bc370 / server:0x0c6910
};

struct CUtlHashMapBase16g {
    int32_t m_Size;                      // +0x00
    int32_t m_Align04;                   // +0x04
    CUtlMem16g<int32_t> m_vecHash;       // +0x08
    CBitVec16g m_bits;                   // +0x18
    CUtlMem16g<CHashNode24_16g> m_Nodes; // +0x30
    int32_t m_iSentinel;                 // +0x40
    int32_t m_cElements;                 // +0x44
    int32_t m_nMaxElement;               // +0x48
    int32_t m_iFirstFree;                // +0x4c
    int32_t m_iLastFree;                 // +0x50

    void Purge(); // client:0x0b8940 / server:0x1dd410
};

struct CUtlHashMapOwner16g : CUtlHashMapBase16g {
    bool IsValidIndex(int32_t i) const {
        return i >= 0 && i < m_nMaxElement && m_Nodes.m_pMemory[i].m_iNext >= -1;
    }

    ~CUtlHashMapOwner16g() {
        for (int32_t i = 0; i < m_nMaxElement; ++i) {
            if (IsValidIndex(i)) {
                delete m_Nodes.m_pMemory[i].m_Value;
            }
        }
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iSentinel = -1;
        m_iFirstFree = -1;
        m_iLastFree = -1;
        m_bits.Resize(0, false);
        m_Nodes.Purge();
        m_Size = 0;
        m_vecHash.Purge();
        Purge();
    }
};

static CUtlHashMapOwner16g g_HashMap_c77490;
void* TouchHashMap16g() { return &g_HashMap_c77490; }

// ---- 2. client.dll:0xc770c0 (332 B CHAININFO) ----
// src: guess - protobuf Message with two RepeatedPtrField members and InternalMetadataWithArena
struct CRepPtr16g {
    int32_t allocated_size;
    int32_t header_high;
    IVirtDel16g* elements[1];
};

struct CRepeatedPtrField16g {
    void* arena_;          // +0x00
    int32_t current_size_; // +0x08
    int32_t total_size_;   // +0x0c
    CRepPtr16g* rep_;      // +0x10

    void Destroy() {
        CRepPtr16g* pRep = rep_;
        if (pRep && !arena_) {
            int64_t nCount = pRep->allocated_size;
            IVirtDel16g** ppElems = pRep->elements;
            if (nCount > 0) {
                for (int64_t i = 0; i < nCount; ++i) {
                    delete ppElems[i];
                }
            }
            size_t bytes = static_cast<size_t>(total_size_) * sizeof(void*) + sizeof(int64_t);
            operator delete(rep_, bytes);
        }
        rep_ = nullptr;
    }
};

void UnknownFieldsDtor_9cb140(void* pObj); // src: client.dll:0x9cb140

struct CMetaContainer16g {
    void* unknown_fields_; // +0x00
    void* arena_;          // +0x08

    ~CMetaContainer16g() {
        if (unknown_fields_) {
            UnknownFieldsDtor_9cb140(this);
        }
    }
};

struct CMetaWithArena16g {
    uintptr_t ptr_;

    bool have_unknown_fields_tag() const {
        return (ptr_ & 1u) != 0;
    }
    CMetaContainer16g* mutable_container() const {
        return reinterpret_cast<CMetaContainer16g*>(ptr_ & ~uintptr_t(1));
    }
    void* arena_no_virtual() const {
        if (have_unknown_fields_tag()) {
            return mutable_container()->arena_;
        }
        return reinterpret_cast<void*>(ptr_);
    }

    void Destroy() {
        if (have_unknown_fields_tag() && !arena_no_virtual()) {
            delete mutable_container();
        }
    }
};

extern void* g_ProtoMsgVtblA_db7668[];
extern void* g_ProtoMsgVtblBase_ca3880[];

struct CProtoMsgBase16g {
    void** m_vtable;
    CMetaWithArena16g _internal_metadata_;
    uint64_t _unknown_field_10;
};

struct CProtoMsgWrap16g : CProtoMsgBase16g {
    CRepeatedPtrField16g field_b_;
    CRepeatedPtrField16g field_a_;
    ~CProtoMsgWrap16g() {
        m_vtable = g_ProtoMsgVtblA_db7668;
        field_a_.Destroy();
        field_b_.Destroy();
        _internal_metadata_.Destroy();
        m_vtable = g_ProtoMsgVtblBase_ca3880;
        _internal_metadata_.ptr_ = 0;
    }
};

CProtoMsgWrap16g g_ProtoMsg_16g;
