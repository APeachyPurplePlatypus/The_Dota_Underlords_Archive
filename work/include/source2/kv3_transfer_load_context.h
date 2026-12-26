#pragma once
// The KV3 value and the context of the typed loaders ("CKV3TransferLoadContext"), without tier1/kv3.h
// src: moved from server_gamemodes.h; layout of the context from server.dll:0xb63780..0xb63b30
#include <stddef.h>
#include <stdint.h>

// ---- Lightweight KV3 load interface (non-colliding with tier1/kv3.h) ----
struct CDAC_KV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;
};
static_assert(sizeof(CDAC_KV3MemberName) == 0x10, "CDAC_KV3MemberName size");

struct CDAC_KV3Value {
    uint64_t m_nVal0;
    uint64_t m_nVal1;

    explicit CDAC_KV3Value(bool bValue); // src: server.dll:0xb5bd80
    ~CDAC_KV3Value();                    // src: server.dll:0xb5c5f0
    CDAC_KV3Value* FindMember(const CDAC_KV3MemberName& name, int32_t* pIndex); // src: server.dll:0xb5dc60
    bool GetBool() const;                // src: server.dll:0xb5f010
};
static_assert(sizeof(CDAC_KV3Value) == 0x10, "CDAC_KV3Value size");

// src: mac552 __PRETTY_FUNCTION__ "static void CKV3TransferValHelper<EUnitKeyword, void>::LoadValue(CKV3TransferLoadContext *,
//      const KeyValues3 *, TProtoEnum &)" (the type name occurs in no Windows module; was the guess CDAC_KV3LoadContext).
// guess: class-key (class, by the C prefix) and the member names. src of the layout: server.dll:0xb63780 (constructor),
// 0xb63880 (destructor), 0xb63a40, 0xb63940 (the stack of values), 0xb63b30 (the error text).
class CKV3TransferLoadContext {
public:
    CKV3TransferLoadContext();                  // src: server.dll:0xb63780
    ~CKV3TransferLoadContext();                 // src: server.dll:0xb63880
    void PushValue(CDAC_KV3Value* pValue);      // src: server.dll:0xb63a40 guess: name; the value becomes the root
    void PopValue();                            // src: server.dll:0xb63940 guess: name; the value before it is the root again
    void SetError(const char* pszFormat, ...);  // src: server.dll:0xb63b30 guess: name; clears the success flag and formats the text

    struct Unknown18_t { // guess: use not known
        int32_t m_nIndex; // -1 at first
        void* m_pData;
    };

    int32_t m_bSuccess;         // +0x00 1 at first
    alignas(8) int32_t m_nErrorLength; // +0x08 CBufferString with 8 bytes of its own
    uint32_t m_nErrorAllocated; // +0x0c
    char* m_pszError;           // +0x10
    Unknown18_t m_Unknown18[4]; // +0x18
    void* m_pUnknown58;         // +0x58
    CDAC_KV3Value* m_pRoot;     // +0x60
    CDAC_KV3Value** m_ppStack;  // +0x68 the memory of a CUtlVector of the values
    int32_t m_nStackAllocated;  // +0x70
    uint32_t m_nStackGrowSize;  // +0x74
    int32_t m_nStackDepth;      // +0x78
    CDAC_KV3Value** m_ppStackElements; // +0x80
};
static_assert(offsetof(CKV3TransferLoadContext, m_nErrorLength) == 0x08, "CKV3TransferLoadContext::m_nErrorLength");
static_assert(offsetof(CKV3TransferLoadContext, m_pRoot) == 0x60, "CKV3TransferLoadContext::m_pRoot");
static_assert(sizeof(CKV3TransferLoadContext) == 0x88, "CKV3TransferLoadContext size");
