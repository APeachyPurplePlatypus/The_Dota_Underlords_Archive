#pragma once
// The asset modifiers of an item definition, one list for each modifier class.
// src: stored template name "CUtlRBTree<struct CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier
//      const *,...> *,unsigned short,class CDefLess<...> >::Node_t,...>::NewNode" (server.dll:0x9d1e50)
#include <functional>

#include "econ_asset_modifier_types.h"
#include "tier1/utlmap.h"
#include "tier1/utlvector.h"

class CAssetModifierContainer {
public:
    class CAssetModifierIndex {
    public:
        CAssetModifierIndex() {}
        CAssetModifierIndex(int16_t nType) : m_nValue(nType) {} // src: client.dll:0x1293a9 sign-extends the type number from 16 bits
        bool operator<(const CAssetModifierIndex& other) const { return m_nValue < other.m_nValue; }

        uint32_t m_nValue; // guess: name; unsigned compare at server.dll:0x9cac9a
    };
    typedef CUtlVector<const CAssetModifier*> ModifierList_t;
    typedef CUtlMap<CAssetModifierIndex, ModifierList_t*, unsigned short, CDefLess<CAssetModifierIndex> > ModifierMap_t;

    ~CAssetModifierContainer() { Purge(); }

    // Deletes every modifier and every list. guess: name; the item definition, the item view and the entity classes that hold a
    // container call it before they destroy the map: client.dll:0x8e5aa0, server.dll:0x999620
    void Purge();

    // guess: names of the next three
    void Precache(struct CEntityPrecacheContext* pContext) const; // server.dll:0x9991e0, client.dll:0x8e5660
    void AddModifiers(const CAssetModifierContainer& source, const CAssetModifierCriteria* pCriteria); // server.dll:0x999b60, client.dll:0x8e5fe0
    void ForEachModifier(std::function<void(const CAssetModifier*)> func, const CAssetModifierCriteria* pCriteria) const; // server.dll:0x999370, client.dll:0x8e57f0
    void AddModifier(const CAssetModifier* pModifier, const CAssetModifierCriteria* pCriteria, int nMinPriority = -1); // guess: name; server.dll:0x9999d0
    void AddModifier(CAssetModifier* pModifier); // guess: name; server.dll:0x9997d0, client.dll:0x8e5c50. Sorted by minimum priority

    // The modifiers of one class, or null. guess: name
    template <class MODIFIER>
    const ModifierList_t* GetModifiers() const {
        unsigned short i = m_mapModifiers.Find(MODIFIER::GetStaticType());
        return m_mapModifiers.IsValidIndex(i) ? m_mapModifiers.Element(i) : nullptr;
    }

    // The modifier of one class that applies to an asset, or null. guess: name
    template <class MODIFIER>
    const MODIFIER* FindModifier(const char* pszAssetName) const {
        const ModifierList_t* pModifiers = GetModifiers<MODIFIER>();
        if (!pModifiers)
            return nullptr;
        for (int i = 0; i < pModifiers->Count(); ++i) {
            const CAssetModifier* pModifier = pModifiers->IsValidIndex(i) ? pModifiers->Element(i) : nullptr;
            if (pModifier && pModifier->MatchesAssetName(pszAssetName))
                return static_cast<const MODIFIER*>(pModifier);
        }
        return nullptr;
    }

    ModifierMap_t m_mapModifiers; // +0x00
};
