// src: public SDK game/client/hud.cpp / hud_texture.h (LoadHudTextures, CHud::AddSearchableHudIconToList);
//      str "%s_c%i", "%s_%i_%i_%i_%i";
//      client.dll:0x8af840 (517 B, 3 chunks) + client.dll:0x8b0950 (354 B, CUtlRBTree::Insert)
// Reconstructed Source 2 LTCG Unity Group: game/client/hud.cpp (LoadHudTextures + CUtlDict<CHudTexture*, int>::Insert)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/GL /Ob3 /d2OptimizeMagicStatics- /fp:fast`).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc_iface.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlrbtree.h"
#include "utlrbtree_insert_mode.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
}

struct wrect_t { // src: public SDK shareddefs.h
    int left, right, top, bottom;
};

struct CHudTexturePool { // src: client.dll:0x115f8b8 (CClassMemoryPool<CHudTexture>)
    void* Alloc(); // src: client.dll:0xc06d10
};
extern CHudTexturePool g_HudTextureMemoryPool; // src: client.dll:0x115f8b8

struct CHudTexture { // src: public SDK game/client/hud.h (client.dll:0x8af840, 0x8b6cc0)
    char szShortName[64];
    char szTextureFile[128];
    bool bRenderUsingFont;
    bool bPrecached;
    char cCharacterInFont;
    uint32_t hFont;
    void* textureId;
    float texCoords[4];
    wrect_t rc;

    static void* operator new(size_t n) { return g_pMemAlloc->Alloc(n); }
    static void* operator new(size_t, CHudTexturePool& pool) { return pool.Alloc(); }

    CHudTexture() {
        memset(szShortName, 0, sizeof(szShortName));
        memset(szTextureFile, 0, sizeof(szTextureFile));
        memset(texCoords, 0, sizeof(texCoords));
        memset(&rc, 0, sizeof(rc));
        textureId = nullptr;
        bRenderUsingFont = false;
        bPrecached = false;
        cCharacterInFont = 0;
        hFont = 0;
    }

    CHudTexture& operator=(const CHudTexture& src) {
        if (this == &src)
            return *this;
        _V_strncpy(szShortName, src.szShortName, sizeof(szShortName));
        _V_strncpy(szTextureFile, src.szTextureFile, sizeof(szTextureFile));
        memcpy(texCoords, src.texCoords, sizeof(texCoords));
        textureId = src.textureId;
        rc = src.rc;
        bRenderUsingFont = src.bRenderUsingFont;
        cCharacterInFont = src.cCharacterInFont;
        hFont = src.hFont;
        return *this;
    }
};

struct HudIconDef_t { // src: guess: parsed icon definition entry in HudIconsSource_t::m_vecIcons (client.dll:0x8af840)
    CUtlString m_ShortName;
    CUtlString m_TextureFile;
    CUtlString m_FontName;
    int m_nX, m_nY, m_nWidth, m_nHeight;
    char m_cChar;
};

struct FileWeaponInfo_t { // src: public SDK game/shared/weapon_parse.h (client.dll:0x7a8370, 0x8af840, 0x8afa85)
    void* m_pVtable;                         // +0x00
    CUtlString m_szClassName;                // +0x08
    CUtlString m_szPrintName;                // +0x10
    CUtlString m_szViewModel;                // +0x18
    CUtlString m_szWorldModel;               // +0x20
    CUtlString m_szAnimPrefix;               // +0x28
    CUtlString m_szAmmo1;                    // +0x30
    CUtlString m_szAmmo2;                    // +0x38
    void* m_pField40;                        // +0x40
    void* m_pField48;                        // +0x48
    int32_t m_iSlot;                         // +0x50
    int32_t m_iPosition;                     // +0x54
    int32_t m_iMaxClip1;                     // +0x58
    int32_t m_iMaxClip2;                     // +0x5c
    int32_t m_iDefaultClip1;                 // +0x60
    int32_t m_iDefaultClip2;                 // +0x64
    int32_t m_iWeight;                       // +0x68
    int32_t m_iRumbleEffect;                 // +0x6c
    int32_t m_nField70;                      // +0x70
    int32_t m_nField74;                      // +0x74
    int32_t m_iFlags;                        // +0x78
    bool m_bParsedScript;                    // +0x7c
    bool m_bLoadedHudElements;               // +0x7d
    bool m_bAutoSwitchTo;                    // +0x7e
    bool m_bAutoSwitchFrom;                  // +0x7f
    bool m_bBuiltRightHanded;                // +0x80
    CUtlVector<HudIconDef_t> m_vecIcons;     // +0x88
};
static_assert(offsetof(FileWeaponInfo_t, m_vecIcons) == 0x88, "FileWeaponInfo_t::m_vecIcons offset");

template <class T, class I = int>
struct CHudTextureDict { // src: public SDK tier1/utldict.h CUtlDict<CHudTexture*, int>
    struct DictElement_t {
        char* key;
        T elem;
    };
    struct CKeyLess {
        bool (*m_LessFunc)(const char* const&, const char* const&);
        bool operator()(const DictElement_t& a, const DictElement_t& b) const { return m_LessFunc(a.key, b.key); }
    };
    CUtlRBTreeInsertable<DictElement_t, I, CKeyLess> m_Elements;

    static I InvalidIndex() { return CUtlRBTreeInsertable<DictElement_t, I, CKeyLess>::InvalidIndex(); }
    T& Element(I i) { return m_Elements.Element(i).elem; }
    T& operator[](I i) { return Element(i); }

    I Find(const char* pName) const {
        DictElement_t finder;
        finder.key = const_cast<char*>(pName);
        return m_Elements.Find(finder);
    }

    static char* DupName(const char* pName) {
        if (!pName)
            return nullptr;
        size_t nLen = static_cast<size_t>(static_cast<int>(strlen(pName))) + 1;
        char* pCopy = static_cast<char*>(g_pMemAlloc->Alloc(nLen));
        return strcpy(pCopy, pName);
    }

    I Insert(const char* pName, const T& elem) {
        DictElement_t node;
        node.key = DupName(pName);
        node.elem = elem;
        return m_Elements.Insert(node, 0);
    }
};

void LoadHudTextures(CHudTextureDict<CHudTexture*, int>& list, const FileWeaponInfo_t* pWpnInfo) { // src: client.dll:0x8af840 (517 B, 3 chunks)
    for (int i = 0; i < pWpnInfo->m_vecIcons.Count(); ++i) {
        const HudIconDef_t& def = pWpnInfo->m_vecIcons[i];
        CHudTexture* pTex = new CHudTexture();
        _V_strncpy(pTex->szShortName, def.m_ShortName.Get(), sizeof(pTex->szShortName));
        if (def.m_FontName.Length() > 0) {
            pTex->bRenderUsingFont = true;
            pTex->cCharacterInFont = def.m_cChar;
            _V_strncpy(pTex->szTextureFile, def.m_FontName.Get(), sizeof(pTex->szTextureFile));
        } else {
            pTex->bRenderUsingFont = false;
            _V_strncpy(pTex->szTextureFile, def.m_TextureFile.Get(), sizeof(pTex->szTextureFile));
            pTex->rc.left = def.m_nX;
            pTex->rc.top = def.m_nY;
            pTex->rc.right = pTex->rc.left + def.m_nWidth;
            pTex->rc.bottom = pTex->rc.top + def.m_nHeight;
        }
        list.Insert(pTex->szShortName, pTex);
    }
}

// Sibling real caller in game/client/hud.cpp (client.dll:0x8b6cc0) providing the second call site to
// CUtlRBTree::Insert so /GL /Ob3 keeps Insert out-of-line as shipped.
class CHud { // src: public SDK game/client/hud.h (client.dll:0x8b6cc0)
public:
    void* m_pVtableOrHeader;
    CHudTextureDict<CHudTexture*, int> m_Icons;

    void SetupNewHudTexture(CHudTexture* pTex); // src: client.dll:0x8b6f70
    CHudTexture* AddSearchableHudIconToList(CHudTexture& texture); // src: client.dll:0x8b6cc0
};

CHudTexture* CHud::AddSearchableHudIconToList(CHudTexture& texture) { // src: client.dll:0x8b6cc0
    char szName[512];
    if (texture.bRenderUsingFont) {
        V_snprintf(szName, sizeof(szName), "%s_c%i", texture.szTextureFile, texture.cCharacterInFont);
    } else {
        V_snprintf(szName, sizeof(szName), "%s_%i_%i_%i_%i", texture.szTextureFile, texture.rc.left, texture.rc.top, texture.rc.right, texture.rc.bottom);
    }
    int idx = m_Icons.Find(szName);
    if (idx != m_Icons.InvalidIndex()) {
        CHudTexture* pExisting = m_Icons[idx];
        if (pExisting)
            return pExisting;
    }
    CHudTexture* pIcon = new (g_HudTextureMemoryPool) CHudTexture();
    *pIcon = texture;
    SetupNewHudTexture(pIcon);
    int newIdx = m_Icons.Insert(szName, pIcon);
    return m_Icons[newIdx];
}
