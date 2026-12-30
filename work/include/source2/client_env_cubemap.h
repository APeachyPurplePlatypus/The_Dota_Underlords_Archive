#pragma once

#include "tier1/utlhashmaplarge.h"
#include "tier0_threadtools.h"
#include "resource_strong_handle.h"

// src: guess - client.dll:0x26849c uses signed bit indices and 16-bit counts.
class CEnvironmentMapSlots : public CBitVecT<CVarBitVecBase<unsigned short>> {
public:
    void Clear(int slot)
    {
        uint32_t* word = Base() + (slot >> 5);
        *word &= ~(1 << (slot & 31));
    }

    bool IsAllClear()
    {
        Base()[GetNumDWords() - 1] &= GetEndMask();
        for (int i = GetNumDWords() - 1; i >= 0; --i) {
            if (Base()[i])
                return false;
        }
        return true;
    }
};

extern int g_nEnvironmentMapCacheSize; // src: client.dll:0x1058704
extern CEnvironmentMapSlots g_EnvironmentMapSlots; // src: client.dll:0x11499c8
extern CStrongHandle<InfoForResourceTypeCTextureBase> g_hEnvironmentMapCache; // src: client.dll:0x1149a88
extern CThreadMutex g_EnvironmentMapMutex; // src: client.dll:0x1149c68

void ReleaseEnvironmentMapSlot(int& slot);
