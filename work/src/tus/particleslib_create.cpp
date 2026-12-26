// src: client.dll:0xbc3540 (CParticleProperty::Create, 183 B)
//      client.dll:0xbc4520 (CParticleProperty::AddControlPoint, 203 B)
// Reconstructed Source 2 client CParticleProperty creation and control-point attachment TU.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/particleslib_create.h"

// src: client.dll:0xbc3540 (183 B)
CNewParticleEffect* CParticlePropertyCreate::Create(
    const char* pszParticleName, int iAttachType, const char* pszAttachmentName)
{
    IParticlePropertyModelSource* pModelSrc = reinterpret_cast<IParticlePropertyModelSource*>(m_pOwner);
    void* pModel = pModelSrc ? pModelSrc->GetModelData() : nullptr;
    uint8_t iAttachPoint = 0;
    if (pszAttachmentName && pszAttachmentName[0] != '\0') {
        ParticlePropertyOuter_t* pOuter = reinterpret_cast<ParticlePropertyOuter_t*>(m_pOwnerEntity);
        iAttachPoint = pOuter->m_pAttachmentResolver->LookupAttachment(pModel, pszAttachmentName, pszParticleName);
        if (iAttachPoint == 0) {
            return nullptr;
        }
    }
    Vector vOffset = g_vParticleCreateOrigin;
    return CreateFromAttachment(pszParticleName, iAttachType, iAttachPoint, 0, &vOffset, nullptr);
}

// src: client.dll:0xbc4520 (203 B)
void CParticlePropertyCreate::AddControlPoint(
    CNewParticleEffect* pEffect, int iPoint, void* pEntity, int iAttachType,
    uint8_t nAttachment, int nParentPoint, Vector vecOriginOffset, void* pExtra, Vector vecAngleOffset)
{
    if (!pEffect)
        return;
    int nIndex = FindEffectIndex(pEffect);
    AddControlPointByIndex(
        nIndex, iPoint, pEntity, iAttachType, nAttachment, nParentPoint, vecOriginOffset, pExtra, vecAngleOffset);
}
