// src: RTTI (.?AVCDACServerGCSystem@@)
//      str "SOCreated type = %d owner = %s event=%d\n" @ 0xdfb128
//      imp:tier0.dll!Msg
// Reconstructed CDACServerGCSystem::SOCreated (server.dll:0x31d350, 278 B).

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void __cdecl Msg(const char* pszFmt, ...);

struct SOID_t {
    uint64_t m_id;
    uint32_t m_type;
    uint32_t m_nFlags;
};

namespace GCSDK {
class CSharedObject {
public:
    virtual void Slot00();
    virtual int GetTypeID() const; // +0x08
};

class ISharedObjectListener {
public:
    virtual void SOCreated(SOID_t ownerID, CSharedObject* pObject, int eEvent) = 0;
};

const char* RenderSOID(char* pBuf, SOID_t ownerID); // server.dll:0xb51f00
}

class IBaseGameSystem {
public:
    virtual void BaseSlot00();
    uint64_t m_nBaseState;
};

class CDACServerGCSystem : public IBaseGameSystem {
public:
    void HandleLobbyObject(SOID_t ownerID, GCSDK::CSharedObject* pLobby, GCSDK::CSharedObject* pStaticLobby, GCSDK::CSharedObject* pDynamicLobby); // server.dll:0x31d9e0

    uint64_t m_nStateWords[0x3c8 / 8]; // +0x10..+0x3d8
};
static_assert(sizeof(CDACServerGCSystem) == 0x3d8, "CDACServerGCSystem base size");

class CDACServerGCSystemFull : public CDACServerGCSystem, public GCSDK::ISharedObjectListener {
public:
    // src: guess - ISharedObjectListener::SOCreated override (server.dll:0x31d350)
    virtual void SOCreated(SOID_t ownerID, GCSDK::CSharedObject* pObject, int eEvent) override;
};

void CDACServerGCSystemFull::SOCreated(SOID_t ownerID, GCSDK::CSharedObject* pObject, int eEvent)
{
    char szBuf[128];
    const char* pszOwner = GCSDK::RenderSOID(szBuf, ownerID);
    Msg("SOCreated type = %d owner = %s event=%d\n", pObject->GetTypeID(), pszOwner, eEvent);

    if (pObject->GetTypeID() == 0x65) {
        HandleLobbyObject(ownerID, pObject, nullptr, nullptr);
    }
    if (pObject->GetTypeID() == 0x69) {
        HandleLobbyObject(ownerID, nullptr, pObject, nullptr);
    }
    if (pObject->GetTypeID() == 0x66) {
        HandleLobbyObject(ownerID, nullptr, nullptr, pObject);
    }
}
