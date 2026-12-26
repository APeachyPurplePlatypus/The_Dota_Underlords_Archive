// src: engine/host/gamemodelinfo.cpp (`host.dll:0x1e5a60..0x1e5b07`, CGameModelInfoServer::FindOrLoadModel, 167B, 3 chunks)
// Reconstructed Source 2 Translation Unit: host/gamemodelinfo_server_findorload.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_modelinfo.h"
#include "../../include/source2/tier1/kv3_textparser.h"

struct CResourceNameModelInfo : public CBufferStringFixed<216> {
    explicit CResourceNameModelInfo(const char* pszName); // src: host.dll:0x2a4f50
    bool IsEmpty() const;                                 // src: host.dll:0x2a4f80
    bool HasExtension(uint32_t nExt) const;               // src: host.dll:0x2a4f90
};
static_assert(sizeof(CResourceNameModelInfo) == 0xe0, "CResourceNameModelInfo size");

class IResourceSystemModelInfo {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual const ModelResourceBinding_t* BlockingLoadResourceByName(const CResourceNameModelInfo* pName, const char* pReason) = 0; // +0x188 (slot 49)

    const ModelResourceBinding_t* LoadModelPtr(const CResourceNameModelInfo& name, const char* pReason) {
        if (!name.IsEmpty() && name.HasExtension(0x6c646d76u)) {
            return BlockingLoadResourceByName(&name, pReason);
        }
        return nullptr;
    }
};

extern IResourceSystemModelInfo* g_pResourceSystem; // src: host.dll:0x3a7da0

HModelStrongHandle CGameModelInfoServer::FindOrLoadModel(const char* pszName) { // src: host.dll:0x1e5a60 (167B, 3 chunks)
    if (!pszName || !pszName[0]) {
        return HModelStrongHandle(nullptr);
    }
    const ModelResourceBinding_t* pBinding = g_pResourceSystem->LoadModelPtr(
        CResourceNameModelInfo(pszName), "CGameModelInfo::GetModelIndex() Lazy loading mode");
    return HModelStrongHandle(pBinding);
}
