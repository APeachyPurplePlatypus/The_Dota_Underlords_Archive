#pragma once
// src: RTTI CGameSurfacePropertiesList : CSurfacePropReloadableDataTable<CGameSurfaceProperties>
//      : CSurfacePropReloadableDataTableBase : CSurfacePropDataTableBase (COL server.dll:0x10361a8, vtable 0xef25b8:
//      slot 0 0x769b90, slot 1 0x769b60, slot 2 0x753550, slot 3 0x753760); base ctor server.dll:0xbce7e0.
// Note: work/include/source2/server_surface_properties.h (frozen) declares this class with an opaque +0x08 member and
// a virtual destructor; the vtable has no destructor slot, and +0x08..+0x20 are the reloadable base's members below.

#include "../../../include/source2/tier1/kv3.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszStr); // src: imp:tier0.dll!V_atoi

// Source 2 tier1 CUtlStringToken (4-byte case-insensitive MurmurHash2 of the string; 0 for an empty string).
class CUtlStringToken {
public:
    CUtlStringToken() = default;
    CUtlStringToken(const char* pszString)
    {
        if (pszString && *pszString) {
            m_nHashCode = MurmurHash2(pszString, 0x31415926u);
            if (g_bTrackStringTokens)
                RegisterStringToken(m_nHashCode, pszString, false, true);
        } else {
            m_nHashCode = 0;
        }
    }

    uint32_t m_nHashCode;
};

// 24-byte element of the server's surface table (layout from server.dll:0x753550 and slot 1 0x769b60).
struct CGameSurfaceProperties {
    float m_flMaxSpeedFactor;                    // +0x00 "maxspeedfactor"
    float m_flJumpFactor;                        // +0x04 "jumpfactor"
    float m_flBulletPenetrationDistanceModifier; // +0x08 "bulletPenetrationDistanceModifier"
    float m_flBulletPenetrationDamageModifier;   // +0x0c "bulletPenetrationDamageModifier"
    CUtlStringToken m_LegacyMaterialTag;         // +0x10 "legacymaterialtag"
    uint16_t m_nGameMaterial;                    // +0x14 "gamematerial"
    bool m_bClimbable;                           // +0x16 "climbable"
    bool m_bIsStairs;                            // +0x17 "isstairs"
};
static_assert(sizeof(CGameSurfaceProperties) == 0x18, "CGameSurfaceProperties size");

// Slot names as in the tier1 surface-property loader interface (host.dll:0x29b7b0 calls them through slots 0..2).
class CSurfacePropDataTableBase {
public:
    virtual void SetCount(int nCount) = 0;                       // slot 0 (server.dll:0x769b90)
    virtual void PrepareSurface(int nIdx, int nBaseIdx) = 0;     // slot 1 (server.dll:0x769b60, copies the base surface)
    virtual void ApplySurfaceKV3(int nIdx, KeyValues3* pKV) = 0; // slot 2
};

class CSurfacePropReloadableDataTableBase : public CSurfacePropDataTableBase {
public:
    CSurfacePropReloadableDataTableBase(const char* pszFileName); // server.dll:0xbce7e0

    CSurfacePropReloadableDataTableBase* m_pNextTable; // +0x08 guess: the ctor links each table into a global list
    CUtlStringKV3 m_FileName;                          // +0x10 ctor argument; LoadFromFile (0x753760) parses this file
    int m_nSurfaceCount;                               // +0x18 set by LoadFromFile from the registry's surface count
};

template <class T>
class CSurfacePropReloadableDataTable : public CSurfacePropReloadableDataTableBase {
public:
    CUtlVectorKV3<T> m_Data; // +0x20 (slot 0 empties and resizes it)
};

class CGameSurfacePropertiesList : public CSurfacePropReloadableDataTable<CGameSurfaceProperties> {
public:
    void ApplySurfaceKV3(int nIdx, KeyValues3* pKV) override;
};
static_assert(offsetof(CGameSurfacePropertiesList, m_nSurfaceCount) == 0x18, "m_nSurfaceCount");
static_assert(offsetof(CGameSurfacePropertiesList, m_Data) == 0x20, "m_Data");
