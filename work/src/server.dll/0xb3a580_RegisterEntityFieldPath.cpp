// src: guess - server.dll:0x3c1b1c and 0x71c574 append an element to a CFieldPath,
// then store the returned 16-bit index in the embedded network vector.
#include "source2/server_entities.h"

ChangeAccessorFieldPathIndex_t RegisterEntityFieldPath(CBaseEntity* pEntity, const CFieldPath& path)
{
    return pEntity->RegisterChangeAccessorFieldPath(path);
}
