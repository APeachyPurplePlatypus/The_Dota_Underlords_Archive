#include "source2/server_econ_wearable.h"

// src: guess - server.dll:0x7e8670 calls the accessor but always accepts.
bool CEconWearable::CheckContextAndAccept(uintptr_t, uintptr_t, uintptr_t, const void* pContext)
{
    Server_WearableReadContextByte(pContext);
    return true;
}
