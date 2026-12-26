// src: public SDK tier1/utlhashtable.h DoInsert(key, value, hash, pDidInsert). client.dll:0x7e7b20 (390 B), called by
//      C_BaseEntity::SetThinkHandle (client.dll:0x7ca5ed).
#include "../../include/source2/tier1/utlhashtable.h"
#include "../../include/source2/tier1_containers.h"

inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) { return a.m_nHashCode == b.m_nHashCode; }

template int CUtlHashtable<CUtlStringToken, uint16_t>::DoInsert(const CUtlStringToken&, uint16_t, uint32_t, bool*);
