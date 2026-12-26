// src: RTTI (.?AV?$CProtoBufMsgMemoryPool@VCMsgClientWelcome_Server@@@GCSDK@@)
// Reconstructed Source 2 GCSDK::CProtoBufMsgMemoryPool<CMsgClientWelcome_Server>::Alloc (server.dll:0x373a00, 158 B).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize);
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

extern void InitDefaults_Welcome();        // src: server.dll:0x5eaf10
extern void* fixed_address_empty_string;   // src: server.dll:0x124e508

struct RepeatedPtrFieldRaw {
    void* m_pArena;
    int32_t m_nCurrentSize;
    int32_t m_nTotalSize;
    void* m_pRep;

    RepeatedPtrFieldRaw() : m_pArena(nullptr), m_nCurrentSize(0), m_nTotalSize(0), m_pRep(nullptr) {}
};
static_assert(sizeof(RepeatedPtrFieldRaw) == 0x18, "RepeatedPtrFieldRaw size");

struct ArenaStringPtr {
    void* m_pPtr;
    void UnsafeSetDefault(void* pDefault) { m_pPtr = pDefault; }
};

class CMsgClientWelcome;
extern CMsgClientWelcome _CMsgClientWelcome_default_instance_; // src: server.dll:0x1269560

struct HasBits1 {
    uint32_t m_Bits[1];
    HasBits1() { ::memset(m_Bits, 0, sizeof(m_Bits)); }
};

class CMsgClientWelcome {
public:
    virtual ~CMsgClientWelcome();
    void* m_pInternalMetadata;
    HasBits1 m_HasBits;
    mutable int32_t m_nCachedSize;
    RepeatedPtrFieldRaw m_repA;
    RepeatedPtrFieldRaw m_repB;
    ArenaStringPtr m_strA;
    ArenaStringPtr m_strB;
    ArenaStringPtr m_strC;
    ArenaStringPtr m_strD;
    uint32_t m_uFields[5];

    void SharedCtor() {
        m_nCachedSize = 0;
        m_strA.UnsafeSetDefault(&fixed_address_empty_string);
        m_strB.UnsafeSetDefault(&fixed_address_empty_string);
        m_strC.UnsafeSetDefault(&fixed_address_empty_string);
        m_strD.UnsafeSetDefault(&fixed_address_empty_string);
        ::memset(m_uFields, 0, sizeof(m_uFields));
    }

    CMsgClientWelcome()
        : m_pInternalMetadata(nullptr)
        , m_HasBits()
        , m_repA()
        , m_repB() {
        if (this != &_CMsgClientWelcome_default_instance_) {
            InitDefaults_Welcome();
        }
        SharedCtor();
    }
};
static_assert(sizeof(CMsgClientWelcome) == 0x80, "CMsgClientWelcome size");

class CMsgClientWelcome_Server : public CMsgClientWelcome {
public:
    CMsgClientWelcome_Server() {}
};
static_assert(sizeof(CMsgClientWelcome_Server) == 0x80, "CMsgClientWelcome_Server size");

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

template class CProtoBufMsgMemoryPool<CMsgClientWelcome_Server>;
}
