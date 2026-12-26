// src: RTTI (.?AVCDACServerGCSystem@@)
//      str "SODestroyed type = %d owner = %s event=%d\n" @ 0xdfb220
//      imp:tier0.dll!Msg
// Reconstructed CDACServerGCSystem::SODestroyed (server.dll:0x31d610, 171 B).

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
    virtual void SODestroyed(SOID_t ownerID, CSharedObject* pObject, int eEvent) = 0;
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
    void OnObjectDestroyed(SOID_t ownerID, GCSDK::CSharedObject* pObject, int nReason); // server.dll:0x31e060

    uint64_t m_nStateWords[0x3c8 / 8]; // +0x10..+0x3d8
};
static_assert(sizeof(CDACServerGCSystem) == 0x3d8, "CDACServerGCSystem base size");

class CDACServerGCSystemFull : public CDACServerGCSystem, public GCSDK::ISharedObjectListener {
public:
    // src: guess - ISharedObjectListener::SODestroyed override (server.dll:0x31d610)
    virtual void SODestroyed(SOID_t ownerID, GCSDK::CSharedObject* pObject, int eEvent) override;
};

void CDACServerGCSystemFull::SODestroyed(SOID_t ownerID, GCSDK::CSharedObject* pObject, int eEvent)
{
    char szBuf[128];
    const char* pszOwner = GCSDK::RenderSOID(szBuf, ownerID);
    Msg("SODestroyed type = %d owner = %s event=%d\n", pObject->GetTypeID(), pszOwner, eEvent);
    pObject->GetTypeID();
    OnObjectDestroyed(ownerID, pObject, 2);
}
