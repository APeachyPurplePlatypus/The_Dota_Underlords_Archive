// src: RTTI (.?AVCSoundOpGameSystem@@ @ client.dll:0x2c6ed0, .?AVCMsgSosSetLibraryStackFields@@ @ work/protos/gen/gameevents.pb.h)
//      global g_pSoundOpSystem (client.dll:0x111bd40)
//      client.dll:0x2c7380 (87 B) - CSoundOpGameSystem::OnSetLibraryStackFields

#include <stddef.h>
#include <stdint.h>
#include <string>
#include "source2/interfaces/iapp_system.h"

// src: libsoundsystem.dylib CSoundOpSystem slots 0..30 (client.dll:0x111bd40)
class ISoundOpLibraryStackSystem : public IAppSystem {
public:
    virtual void SosSlot11() = 0;
    virtual void SosSlot12() = 0;
    virtual void SosSlot13() = 0;
    virtual void SosSlot14() = 0;
    virtual void SosSlot15() = 0;
    virtual void SosSlot16() = 0;
    virtual void SosSlot17() = 0;
    virtual void SosSlot18() = 0;
    virtual void SosSlot19() = 0;
    virtual void SosSlot20() = 0;
    virtual void SosSlot21() = 0;
    virtual void SosSlot22() = 0;
    virtual void SosSlot23() = 0;
    virtual void SosSlot24() = 0;
    virtual void SosSlot25() = 0;
    virtual void SosSlot26() = 0;
    virtual void SosSlot27() = 0;
    virtual void SosSlot28() = 0;
    virtual void SetLibraryStackField(uint32_t unStackHash, uint32_t unFieldHash, void* pValue, uint16_t nType) = 0; // slot 29 (+0xe8)
    virtual void SetLibraryStackFields(uint32_t unStackHash, const char* pPackedFields, int nLen) = 0;               // slot 30 (+0xf0)
};

extern ISoundOpLibraryStackSystem* g_pSoundOpSystem; // src: client.dll:0x111bd40

// src: work/protos/gen/gameevents.pb.h CMsgSosSetLibraryStackFields member layout
struct CMsgSosSetLibraryStackFieldsView {
    void* m_pVtable;                 // +0x00 (google::protobuf::Message vptr)
    void* m_pInternalMetadata;       // +0x08 _internal_metadata_
    uint32_t m_unHasBits;            // +0x10 _has_bits_
    int32_t m_nCachedSize;           // +0x14 _cached_size_
    const std::string* m_pPackedFields; // +0x18 packed_fields_ (ArenaStringPtr)
    uint32_t m_unStackHash;          // +0x20 stack_hash_
};
static_assert(offsetof(CMsgSosSetLibraryStackFieldsView, m_pPackedFields) == 0x18, "packed_fields_ offset");
static_assert(offsetof(CMsgSosSetLibraryStackFieldsView, m_unStackHash) == 0x20, "stack_hash_ offset");

// src: guess - CSoundOpGameSystem::OnSetLibraryStackFields (client.dll:0x2c7380)
bool CSoundOpGameSystem_OnSetLibraryStackFields(void* pSelf, const CMsgSosSetLibraryStackFieldsView* pMsg) {
    (void)pSelf;
    const std::string* pPacked = pMsg->m_pPackedFields;
    const char* pData = pPacked->c_str();
    int nLen = static_cast<int>(pPacked->size());
    uint32_t unStackHash = pMsg->m_unStackHash;
    if (nLen > 0) {
        g_pSoundOpSystem->SetLibraryStackFields(unStackHash, pData, nLen);
    } else {
        g_pSoundOpSystem->SetLibraryStackField(unStackHash, 0xFFFFFFFFu, nullptr, 0);
    }
    return true;
}
