// src: disassembly server.dll:0x94b600; public Source SDK game/server (gEntList.FindEntityByClassname loop)
#define GAME_DLL
#include "source2/server_skybox_reference.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_handle_lookup.h"

CUtlSymbolLarge AllocPooledString(const char* pszValue); // src: server.dll:0xb299e0

inline CBaseEntity* FindEntityByClassname(CBaseEntity* pStartEntity, const char* pszName)
{
    CEntityByClassnameIterator iter(pStartEntity, AllocPooledString(pszName).String(), 0, 0);
    return iter.Next();
}

// server.dll:0x94b600 (398 B)
CSkyCamera* CSkyboxReference::GetSkyCamera()
{
    if (!EntityInstanceFromHandle(g_pEntityList, m_hSkyCamera)) {
        CBaseEntity* pEntity = nullptr;
        while ((pEntity = FindEntityByClassname(pEntity, "sky_camera")) != nullptr) {
            CSkyCamera* pSkyCamera = dynamic_cast<CSkyCamera*>(pEntity);
            if (pSkyCamera && m_worldGroupId == static_cast<CEntityInstance*>(pSkyCamera)->m_worldGroupId) {
                SetHandlePartsFromEntity(m_hSkyCamera, pSkyCamera);
                break;
            }
        }
    }
    return static_cast<CSkyCamera*>(EntityInstanceFromHandle(g_pEntityList, m_hSkyCamera));
}
