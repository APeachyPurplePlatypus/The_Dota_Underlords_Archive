// src: schema CDAC_NPC::m_vecParticleAttachments (+0x5a8); only caller server.dll:0x2ccb10 (tail jump after the test for a DAC unit)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_entities.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// The networked vector starts with a vector of strings (elements of 8 bytes, compared with CUtlString::operator== and assigned with
// CUtlString::Set below); server_entities.h still has the member as raw bytes. guess: name
inline CUtlVector<CUtlString>& ParticleAttachmentNames(CDAC_NPC* pUnit)
{
    return reinterpret_cast<CUtlVector<CUtlString>&>(pUnit->m_vecParticleAttachments);
}

// server.dll:0x2bcc80 (459 B). guess: name; most likely a CDAC_NPC member in the shipped source.
// Numbers start at 1; the caller answers 0 for an entity that is not a unit.
uint8_t DAC_FindOrAddParticleAttachment(CDAC_NPC* pUnit, const char* pszAttachmentName)
{
    CUtlVector<CUtlString>& vecNames = ParticleAttachmentNames(pUnit);
    int nIndex = vecNames.Find(pszAttachmentName);
    if (nIndex != vecNames.InvalidIndex())
        return static_cast<uint8_t>(nIndex + 1);
    return static_cast<uint8_t>(vecNames.AddToTail(pszAttachmentName) + 1);
}
