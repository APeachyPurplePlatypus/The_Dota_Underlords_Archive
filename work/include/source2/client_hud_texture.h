#pragma once
// src: public Source SDK game/client/hud.h (CHudTexture, CHud::AddUnsearchableHudIconToList, CHud::SetupNewHudTexture) and hud.cpp;
//      layout from client.dll:0x8b6cc0 (constructor and assignment expanded), 0x8b6f70 and 0x8b6a90; str "%s_c%i", "%s_%i_%i_%i_%i".
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "resource_strong_handle.h"
#include "tier1/mempool_mt.h"
#include "tier1/utldict.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy

// src: public Source SDK vgui_controls / game/shared wrect_t
struct wrect_t {
    int left;
    int right;
    int top;
    int bottom;
};

class CHudTexture {
public:
    CHudTexture() {
        memset(szShortName, 0, sizeof(szShortName));
        memset(szTextureFile, 0, sizeof(szTextureFile));
        memset(texCoords, 0, sizeof(texCoords));
        memset(&rc, 0, sizeof(rc));
        hMaterial = nullptr;
        bRenderUsingFont = false;
        bPrecached = false;
        cCharacterInFont = 0;
        hFont = 0;
    }

    CHudTexture& operator=(const CHudTexture& src) {
        if (this == &src) {
            return *this;
        }
        _V_strncpy(szShortName, src.szShortName, sizeof(szShortName));
        _V_strncpy(szTextureFile, src.szTextureFile, sizeof(szTextureFile));
        memcpy(texCoords, src.texCoords, sizeof(texCoords));
        hMaterial = src.hMaterial;
        rc = src.rc;
        bRenderUsingFont = src.bRenderUsingFont;
        cCharacterInFont = src.cCharacterInFont;
        hFont = src.hFont;
        return *this;
    }

    bool LoadMaterial(); // src: client.dll:0x8b6a90 guess: name

    char szShortName[64];       // +0x00
    char szTextureFile[128];    // +0x40
    bool bRenderUsingFont;      // +0xc0
    bool bPrecached;            // +0xc1
    char cCharacterInFont;      // +0xc2
    uint32_t hFont;             // +0xc4
    ResourceHandle_t hMaterial; // +0xc8 guess: name (the SDK has textureId here)
    float texCoords[4];         // +0xd0
    wrect_t rc;                 // +0xe0
};
static_assert(offsetof(CHudTexture, hFont) == 0xc4, "CHudTexture::hFont");
static_assert(offsetof(CHudTexture, texCoords) == 0xd0, "CHudTexture::texCoords");
static_assert(sizeof(CHudTexture) == 0xf0, "CHudTexture size");

class CHud {
public:
    CHudTexture* GetIcon(const char* szIcon) {
        int i = m_Icons.Find(szIcon);
        if (i == m_Icons.InvalidIndex()) {
            return nullptr;
        }
        return m_Icons.m_Elements[i];
    }
    CHudTexture* AddUnsearchableHudIconToList(CHudTexture& texture); // src: client.dll:0x8b6cc0
    void SetupNewHudTexture(CHudTexture* t);                         // src: client.dll:0x8b6f70

    void* m_pUnk00;                   // +0x00
    CUtlDict<CHudTexture*> m_Icons;   // +0x08
};
