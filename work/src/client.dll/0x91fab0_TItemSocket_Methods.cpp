// src: RTTI (.?AV?$TItemSocket@VCProtoItemSocket_Empty@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Autograph@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Color@@@@)
// Proto provenance: work/protos/econ_gcmessages.proto (CProtoItemSocket, lines 735-743)
// Reconstructed Source 2 TItemSocket<T> virtual methods:
//   FormatSocketDesc (0x91fab0, 107 B), FormatSocketName (0x91fb20, 107 B),
//   LookupRequiredItemSlot (0x91fe00, 62 B), SetRequiredType (0x91fe40, 168 B),
//   SetGemDefIndex (0x91fb90, 168 B), SetIsTradable (0x91fc60, 174 B),
//   SetRequiredItemSlot (0x91fd30, 202 B), and Clone (0x91ff50, 170 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <string>

#include "source2/legacy/econ_item_schema.h"
#include "source2/tier1/fmtstr.h"

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize);  // slot 1 (+0x08)
    virtual void v2();
    virtual void* Realloc(void* pMem, size_t nSize);
    virtual void v4();
    virtual void Free(void* pMem);      // slot 5 (+0x28)
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

struct CEconItemSchemaWrapper {
    void* m_pVtable;
    CEconItemSchema m_Schema;
};
static_assert(offsetof(CEconItemSchemaWrapper, m_Schema) == 0x08, "m_Schema offset");

extern CEconItemSchemaWrapper* GetItemSchema(); // src: client.dll:0x918b80

class IItemSocket;
extern IItemSocket* CreateItemSocketByDefIndex(uint32_t nGemDefIndex); // src: client.dll:0x916630

extern std::string g_fixed_address_empty_string; // src: client.dll:0x1115c10

class CProtoItemSocket;
extern CProtoItemSocket g_CProtoItemSocket_default_instance; // src: client.dll:0x113a8e0
extern void InitCProtoItemSocketSCC();                       // src: client.dll:0x480140

// work/protos/econ_gcmessages.proto:735-743
class CProtoItemSocket {
public:
    virtual ~CProtoItemSocket();

    void* m_internal_metadata;          // +0x08
    uint32_t m_has_bits[1];             // +0x10
    int32_t m_cached_size;              // +0x14
    std::string* m_required_hero;       // +0x18
    std::string* m_required_item_slot;  // +0x20
    uint64_t m_item_id;                 // +0x28
    uint32_t m_attr_def_index;          // +0x30
    uint32_t m_required_type;           // +0x34
    uint32_t m_gem_def_index;           // +0x38
    bool m_not_tradable;                // +0x3c

    void SharedCtor() {
        m_cached_size = 0;
        m_required_hero = &g_fixed_address_empty_string;
        m_required_item_slot = &g_fixed_address_empty_string;
        memset(&m_item_id, 0,
               static_cast<size_t>(reinterpret_cast<char*>(&m_not_tradable) -
                                   reinterpret_cast<char*>(&m_item_id)) +
                   sizeof(m_not_tradable));
    }

    CProtoItemSocket()
        : m_internal_metadata(nullptr)
        , m_has_bits{ 0 } {
        if (this != &g_CProtoItemSocket_default_instance) {
            InitCProtoItemSocketSCC();
        }
        SharedCtor();
    }

    inline void set_required_type(uint32_t value) {
        m_has_bits[0] |= 0x10u;
        m_required_type = value;
    }

    inline void set_gem_def_index(uint32_t value) {
        m_has_bits[0] |= 0x20u;
        m_gem_def_index = value;
    }

    inline void set_not_tradable(bool value) {
        m_has_bits[0] |= 0x40u;
        m_not_tradable = value;
    }

    void set_required_item_slot(const char* pszSlotName); // src: client.dll:0x7372c0
};
static_assert(sizeof(CProtoItemSocket) == 0x40, "CProtoItemSocket size");
static_assert(offsetof(CProtoItemSocket, m_has_bits) == 0x10, "m_has_bits offset");
static_assert(offsetof(CProtoItemSocket, m_required_hero) == 0x18, "m_required_hero offset");
static_assert(offsetof(CProtoItemSocket, m_required_item_slot) == 0x20, "m_required_item_slot offset");
static_assert(offsetof(CProtoItemSocket, m_gem_def_index) == 0x38, "m_gem_def_index offset");
static_assert(offsetof(CProtoItemSocket, m_not_tradable) == 0x3c, "m_not_tradable offset");

class IItemSocket {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool ParseFromString(const std::string* pStr); // slot 4 (+0x20)
    virtual bool SerializeToString(std::string* pStr) const; // slot 5 (+0x28)
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual const char* GetSocketTypeToken() const; // slot 22 (+0xb0)
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void FormatLocalized(void* pOut, const char* pszToken, void* pArgs) const; // slot 27 (+0xd8)
};

class CProtoItemSocket_Empty {
public:
    void* m_pVtable;               // +0x00 (object +0x08)
    void* m_internal_metadata;     // +0x08 (object +0x10)
    uint32_t m_has_bits[1];        // +0x10 (object +0x18)
    int32_t m_cached_size;         // +0x14 (object +0x1c)
    CProtoItemSocket* m_socket;    // +0x18 (object +0x20)

    inline const CProtoItemSocket& socket() const {
        const CProtoItemSocket* p = m_socket;
        return p != nullptr ? *p : g_CProtoItemSocket_default_instance;
    }

    inline CProtoItemSocket* mutable_socket() {
        m_has_bits[0] |= 1u;
        if (!m_socket) {
            m_socket = new CProtoItemSocket();
        }
        return m_socket;
    }
};
static_assert(offsetof(CProtoItemSocket_Empty, m_has_bits) == 0x10, "Empty m_has_bits offset");
static_assert(offsetof(CProtoItemSocket_Empty, m_socket) == 0x18, "Empty m_socket offset");

class CProtoItemSocket_Autograph {
public:
    void* m_pVtable;               // +0x00 (object +0x08)
    void* m_internal_metadata;     // +0x08 (object +0x10)
    uint32_t m_has_bits[1];        // +0x10 (object +0x18)
    int32_t m_cached_size;         // +0x14 (object +0x1c)
    std::string* m_autograph;      // +0x18 (object +0x20)
    CProtoItemSocket* m_socket;    // +0x20 (object +0x28)

    inline const CProtoItemSocket& socket() const {
        const CProtoItemSocket* p = m_socket;
        return p != nullptr ? *p : g_CProtoItemSocket_default_instance;
    }

    inline CProtoItemSocket* mutable_socket() {
        m_has_bits[0] |= 2u;
        if (!m_socket) {
            m_socket = new CProtoItemSocket();
        }
        return m_socket;
    }
};
static_assert(offsetof(CProtoItemSocket_Autograph, m_has_bits) == 0x10, "m_has_bits offset");
static_assert(offsetof(CProtoItemSocket_Autograph, m_socket) == 0x20, "m_socket offset");

struct ItemDefIndex_t {
    uint32_t m_nValue;
};
static_assert(sizeof(ItemDefIndex_t) == 4, "ItemDefIndex_t size");

template <typename ProtoT>
class TItemSocket : public IItemSocket {
public:
    ProtoT m_Proto; // +0x08

    // client.dll:0x91fab0 & server.dll:0x9c97c0 (107 B)
    virtual void FormatSocketDesc(void* pOut, void* pArgs) const {
        FormatLocalized(pOut, CFmtStrN<256>("Econ_Socket_%s_Desc", GetSocketTypeToken()).m_szBuf, pArgs);
    }

    // client.dll:0x91fb20 & server.dll:0x9c9830 (107 B)
    virtual void FormatSocketName(void* pOut, void* pArgs) const {
        FormatLocalized(pOut, CFmtStrN<256>("Econ_Socket_%s_Name", GetSocketTypeToken()).m_szBuf, pArgs);
    }

    // client.dll:0x91fe00, 0x920270 & server.dll:0x9c9f80 (62 B)
    virtual void* LookupRequiredItemSlot() const {
        CEconItemSchema* pSchema = &GetItemSchema()->m_Schema;
        return pSchema->LookupSlotByName(m_Proto.socket().m_required_item_slot->c_str());
    }

    // client.dll:0x91fe40, 0x9202b0 & server.dll:0x9c9fc0 (168 B)
    virtual void SetRequiredType(uint32_t nRequiredType) {
        m_Proto.mutable_socket()->set_required_type(nRequiredType);
    }

    // client.dll:0x91fb90, 0x920000 & server.dll:0x9c9d10 (168 B)
    virtual void SetGemDefIndex(ItemDefIndex_t nDefIndex) {
        m_Proto.mutable_socket()->set_gem_def_index(nDefIndex.m_nValue);
    }

    // client.dll:0x91fc60, 0x9200d0 & server.dll:0x9c9de0 (174 B)
    virtual void SetIsTradable(bool bTradable) {
        m_Proto.mutable_socket()->set_not_tradable(!bTradable);
    }

    // client.dll:0x91fd30, 0x9201a0 & server.dll:0x9c9eb0 (202 B)
    virtual void SetRequiredItemSlot(int nSlotIndex) {
        CEconItemSchema* pSchema = &GetItemSchema()->m_Schema;
        CProtoItemSocket* pSocket = m_Proto.mutable_socket();
        pSocket->set_required_item_slot(pSchema->GetSlotName(nSlotIndex));
    }

    // client.dll:0x91ff50, 0x920380 & server.dll:0x9ca090 (170 B)
    virtual IItemSocket* Clone() const {
        IItemSocket* pClone = CreateItemSocketByDefIndex(m_Proto.socket().m_gem_def_index);
        std::string strSerialized;
        SerializeToString(&strSerialized);
        pClone->ParseFromString(&strSerialized);
        return pClone;
    }
};
static_assert(offsetof(TItemSocket<CProtoItemSocket_Autograph>, m_Proto) == 0x08, "m_Proto offset");

template class TItemSocket<CProtoItemSocket_Empty>;
template class TItemSocket<CProtoItemSocket_Autograph>;
