#pragma once
// src: RTTI (.?AVCGameSceneNode@@ in server.dll & client.dll);
//      disasm server.dll:0x757d00 / client.dll:0x715430 (71 B x2, RefreshParentLink),
//             server.dll:0x75b2c0 / client.dll:0x71b3d0 (79 B x2, GetAttachmentName, str "none"/"absorigin");
//      reads frozen source2/client_entities.h & source2/tier1_containers.h read-only.
// Canonical Source 2 CGameSceneNode helper ops header (0 duplicated fields).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/tier1_containers.h"

struct CSceneNodeUtlString : public CUtlString {
    CSceneNodeUtlString() { m_pString = nullptr; }
    explicit CSceneNodeUtlString(const char* pszText) {
        m_pString = nullptr;
        Assign(pszText);
    }
    void Assign(const char* pszText); // src: server.dll:0xbddc80, client.dll:0xaf57d0
    void Set(const char* pszText);    // src: server.dll:0xbdc7b0, client.dll:0xaf4a10
};

struct CSceneNodeStringToken {
    uint32_t m_nHashCode;
};
static_assert(sizeof(CSceneNodeStringToken) == 4, "CSceneNodeStringToken size");

extern void* ResolveSceneNodeParentHandle(void* pHandle); // src: server.dll:0x755e80, client.dll:0x7137b0

class CGameSceneNodeOps : public CGameSceneNode {
public:
    void DetachFromCurrentParent(); // src: server.dll:0x758980, client.dll:0x7160b0
    void AttachToResolvedParent();  // src: server.dll:0x758540, client.dll:0x715c70

    void RefreshParentLink();                                        // src: server.dll:0x757d00, client.dll:0x715430 (71 B x2)
    CSceneNodeUtlString GetAttachmentName(CSceneNodeStringToken tok);// src: server.dll:0x75b2c0, client.dll:0x71b3d0 (79 B x2)
};
