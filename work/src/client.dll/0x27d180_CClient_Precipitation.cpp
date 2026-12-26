// src: RTTI - CClient_Precipitation
#include "source2/client_precipitation.h"

// src: guess - dispatch the entity instance spawn hook before virtual Spawn.
void CClient_Precipitation::DispatchSpawn(CEntityKeyValues* pKV)
{
    Precipitation_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
}
