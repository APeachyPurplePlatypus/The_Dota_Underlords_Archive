// src: RTTI .?AVCSave@@ (ISave slots 65 and 66, server.dll:0xef3760, client.dll:0xe51780);
//      public SDK game/shared/saverestore.cpp CSave::WriteEntityPtr, MAX_ENTITYARRAY.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/csave_block_ops.h"
#include "source2/entity2saverestore.h"

#define MAX_ENTITYARRAY 1024

// server.dll:0x73c290, client.dll:0x6fb8e0
void CSave::WriteEntityPtr(const char* pname, CBaseEntity* const* ppEntity, int32_t count)
{
    int32_t entityArray[MAX_ENTITYARRAY];
    for (int32_t i = 0; i < count && i < MAX_ENTITYARRAY; i++) {
        entityArray[i] = GetGameSaveRestoreInfoData()->GetEntityIndex(ppEntity[i]);
    }
    WriteInt(pname, entityArray, count);
}

// server.dll:0x73c320, client.dll:0x6fb970
void CSave::WriteEntityPtrData(CBaseEntity* const* ppEntity, int32_t count)
{
    int32_t entityArray[MAX_ENTITYARRAY];
    for (int32_t i = 0; i < count && i < MAX_ENTITYARRAY; i++) {
        entityArray[i] = GetGameSaveRestoreInfoData()->GetEntityIndex(ppEntity[i]);
    }
    WriteIntData(entityArray, count);
}
