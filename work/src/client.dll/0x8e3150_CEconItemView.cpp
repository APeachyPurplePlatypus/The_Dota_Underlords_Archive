// src: RTTI (.?AVC_EconItemView@@ in client.dll, shared game/shared/econ/econ_item_view.cpp CEconItemView;
//      str "dynamic_recipe" @ 0xeb0ee0, str "pennant" @ 0xeb0ef0)
// Reconstructed Source 2 CEconItemView straight-line methods (2 RVAs in client.dll + 2 exact 1:1 twins in server.dll):
//   BIsDynamicRecipe (0x8f23e0, 82 B), BIsPennant (0x8f2440, 106 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IEconItemDefView {
public:
    virtual void v00();
    virtual const char* GetItemClass() const; // slot 1 (+0x08)
};

class CEconItemView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual const IEconItemDefView* GetItemDefinition() const; // slot 11 (+0x58)

    bool BIsDynamicRecipe() const;
    bool BIsPennant() const;
};

// client.dll:0x8f23e0 (82 B), server.dll:0x99ab30 (82 B)
bool CEconItemView::BIsDynamicRecipe() const {
    const IEconItemDefView* pDef = GetItemDefinition();
    if (!pDef) {
        return false;
    }
    const char* pszClass = pDef->GetItemClass();
    if (!pszClass || !pszClass[0]) {
        return false;
    }
    return strcmp(pDef->GetItemClass(), "dynamic_recipe") == 0;
}

// client.dll:0x8f2440 (106 B), server.dll:0x99ab90 (106 B)
bool CEconItemView::BIsPennant() const {
    const IEconItemDefView* pDef = GetItemDefinition();
    if (!pDef) {
        return false;
    }
    const char* pszClass = pDef->GetItemClass();
    if (!pszClass || !pszClass[0]) {
        return false;
    }
    return strcmp(pDef->GetItemClass(), "pennant") == 0;
}
