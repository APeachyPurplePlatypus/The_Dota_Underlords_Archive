// EntityIOConnectionDesc_t constructor & Init.
// src: public Source 2 SDK entity2/entityio.h (EntityIOConnectionDesc_t in entity_io_output.h);
//      server.dll:0xb34b30 (165 B) & server.dll:0xb34f30 (136 B, src: guess - Init).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/entity_io.h"

// src: server.dll:0xb34b30
EntityIOConnectionDesc_t::EntityIOConnectionDesc_t(
    EntityIOTargetType_t nTargetType,
    const char* pszTarget,
    const char* pszInput,
    const char* pszValue,
    int nTimesToFire,
    float flDelay)
{
    m_nTargetType = nTargetType;
    m_targetDesc = g_pEntitySystem->AllocPooledString(pszTarget);
    m_targetInput = g_pEntitySystem->AllocPooledString(pszInput);
    m_valueOverride = pszValue ? g_pEntitySystem->AllocPooledString(pszValue) : CUtlSymbolLarge();
    m_nTimesToFire = nTimesToFire;
    m_flDelay = flDelay;
}

// src: guess - EntityIOConnectionDesc_t::Init (server.dll:0xb34f30, same body as ctor without member initialization)
void InitEntityIOConnectionDesc(
    EntityIOConnectionDesc_t* pDesc,
    EntityIOTargetType_t nTargetType,
    const char* pszTarget,
    const char* pszInput,
    const char* pszValue,
    int nTimesToFire,
    float flDelay)
{
    pDesc->m_nTargetType = nTargetType;
    pDesc->m_targetDesc = g_pEntitySystem->AllocPooledString(pszTarget);
    pDesc->m_targetInput = g_pEntitySystem->AllocPooledString(pszInput);
    pDesc->m_valueOverride = pszValue ? g_pEntitySystem->AllocPooledString(pszValue) : CUtlSymbolLarge();
    pDesc->m_nTimesToFire = nTimesToFire;
    pDesc->m_flDelay = flDelay;
}
