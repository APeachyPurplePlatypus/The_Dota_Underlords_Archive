#include "source2/client_font_set.h"
#include "source2/client_hud_texture.h"
#include "source2/interfaces/ifontmanager.h"
#include "source2/tier1/utlsymbol.h"

// src: guess - client.dll:0x8b6fb0 compares the font file against the alias group.
static CClientFontSet* FindFontSet(const char* aliasGroup)
{
    for (int i = 0; i < g_ClientFontSets.Count(); ++i) {
        if (V_stricmp_fast(aliasGroup, g_ClientFontSets[i]->m_strFontFile.Get()) == 0)
            return g_ClientFontSets[i];
    }
    return nullptr;
}

// src: public Source SDK game/client/hud.cpp, client.dll:0x8b6f70
void CHud::SetupNewHudTexture(CHudTexture* texture)
{
    if (texture->bRenderUsingFont) {
        // The HUD requires ClientScheme to be registered.
        CClientFontSet* scheme = FindFontSet("ClientScheme");
        texture->hFont = g_pFontManager->FindOrCreateFont(
            texture->szTextureFile, scheme->m_strFontFile.Get(), true);
        texture->rc.left = texture->rc.top = 0;
        texture->rc.right = g_pFontManager->GetCharacterWidth(texture->hFont, texture->cCharacterInFont);
        texture->rc.bottom = g_pFontManager->GetFontTall(texture->hFont);
    } else {
        texture->hMaterial = nullptr;
        texture->texCoords[0] = texture->texCoords[1] =
            texture->texCoords[2] = texture->texCoords[3] = 0.0f;
        texture->LoadMaterial();
    }
}
