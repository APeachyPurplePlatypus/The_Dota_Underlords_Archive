// src: str "CUtlRBTree<struct CUtlMap<enum WeaponSound_t,class CUtlString,unsigned short,bool (__cdecl*)(enum WeaponSound_t const &,enum WeaponSound_t const &)>::Node_t,unsigned short,...>::NewNode"
//      str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// client.dll:0x7a1de0 CUtlRBTree<CUtlMap<WeaponSound_t,CUtlString,unsigned short,...>::Node_t,...>::NewNode (635 B, chained)
// CUtlString copy constructor routes through CUtlString::Set (FUN_00bf7c40).

// src: RTTI WeaponSound_t (public/soundemittersystem; enum with int-sized storage, copied as a 4-byte key)
enum WeaponSound_t { WEAPON_SOUND_EMPTY = 0 };

#include <stdint.h>
#include "../../include/source2/tier1/utlrbtree.h"

class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}
    CUtlString(const CUtlString& src) : m_pString(nullptr) { Set(src.Get()); } // src: FUN_00bf7c40 (Set)
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue); // src: client.dll:0xbf7c40
    char* m_pString;
};

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(K const&, K const&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };
    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

typedef CUtlMap<WeaponSound_t, CUtlString, unsigned short, bool (*)(WeaponSound_t const&, WeaponSound_t const&)> WeaponSoundMap_t;
template unsigned short CUtlRBTree<WeaponSoundMap_t::Node_t, unsigned short, WeaponSoundMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<WeaponSoundMap_t::Node_t, unsigned short>, unsigned short> >::NewNode(WeaponSoundMap_t::Node_t const*);
