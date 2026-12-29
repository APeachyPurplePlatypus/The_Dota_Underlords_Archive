#pragma once

#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct KeyValues3;

// src: RTTI CSurfacePropReloadableDataTable<T> base chain for client.dll CImpactEffectsList
// and server.dll CGameSurfacePropertiesList. Base constructor at client.dll:0xbe4a40.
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
    ~CSurfacePropReloadableDataTableBase();                       // client.dll:0xbe4b90

    CSurfacePropReloadableDataTableBase* m_pNextTable; // +0x08 guess: the ctor links each table into a global list
    CUtlString m_FileName;                          // +0x10 ctor argument; LoadFromFile (0x753760) parses this file
    int m_nSurfaceCount;                               // +0x18 set by LoadFromFile from the registry's surface count
};

template <class T>
class CSurfacePropReloadableDataTable : public CSurfacePropReloadableDataTableBase {
public:
    void SetCount(int nCount) override;

    CUtlVector<T> m_Data; // +0x20 (slot 0 empties and resizes it)
};
