#pragma once
// src: build 552 libmaterialsystem2.dylib CFontManager (46 slots, RTTI verified) ("FontManager_001")
//      + Windows call-site verification on client.dll:0x111bbf8:
//        slot 14 (+0x70): GetFontSystem (client.dll:0x76b88)
//        slot 17 (+0x88): LoadFontFile (client.dll:0x76a84)
//        slot 18 (+0x90): FindFontFamily (client.dll:0x76c88)
//        slot 20 (+0xa0): FindOrCreateFont (client.dll:0x6eb1b3, "ParticleEffectFont", DefaultFontAliasGroup)
//        slot 23 (+0xb8): CreateFontWithWeight (client.dll:0x25d30d, weight 700, DefaultFontAliasGroup)
//        slot 24 (+0xc0): RegisterFontAliasEntry (client.dll:0x76d06)
//        slot 27 (+0xd8): SetFontGlyphRange (client.dll:0x77389)
//        slot 29 (+0xe8): GetFontTall (client.dll:0x820c27)
//        slot 30 (+0xf0): GetCharacterWidth (client.dll:0x8b703a)
//        slot 33 (+0x108): GetCharABCwide (client.dll:0x87c8a4)
//        slot 34 (+0x110): GetFontMetrics (client.dll:0x87c54a)
//        slot 38 (+0x130): ClearFontCache (client.dll:0x8affc5)

#include <stdint.h>
#include "iapp_system.h"

class IFontManager : public IAppSystem {
public:
    virtual void FmSlot11() = 0;
    virtual void FmSlot12() = 0;
    virtual void FmSlot13() = 0;
    virtual void* GetFontSystem() = 0;                                                                   // slot 14 (+0x70) // src: guess - client.dll:0x76b88
    virtual void FmSlot15() = 0;
    virtual void FmSlot16() = 0;
    virtual void LoadFontFile(const char* pszPath) = 0;                                                  // slot 17 (+0x88) // src: guess - client.dll:0x76a84
    virtual void* FindFontFamily(const char* pszName) = 0;                                               // slot 18 (+0x90) // src: guess - client.dll:0x76c88
    virtual void FmSlot19() = 0;
    virtual uint32_t FindOrCreateFont(const char* pszName, const char* pszAliasGroup, bool bFlag) = 0;   // slot 20 (+0xa0) // src: guess - client.dll:0x6eb1b3
    virtual void FmSlot21() = 0;
    virtual void FmSlot22() = 0;
    virtual uint32_t CreateFontWithWeight(const char* pszName, const char* pszFamily, int nTall, int nFlags, bool bAntialias, int nWeight, int nBlur, int nScanlines, int nExtra, int nExtra2 = 0, void* pExtra3 = nullptr) = 0; // slot 23 (+0xb8) // src: guess - client.dll:0x25d30d
    virtual void RegisterFontAliasEntry(const void* pEntry) = 0;                                         // slot 24 (+0xc0) // src: guess - client.dll:0x76d06
    virtual void FmSlot25() = 0;
    virtual void FmSlot26() = 0;
    virtual void SetFontGlyphRange(uint32_t hFont, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6) = 0; // slot 27 (+0xd8) // src: guess - client.dll:0x77389
    virtual void FmSlot28() = 0;
    virtual int GetFontTall(uint32_t hFont) = 0;                                                         // slot 29 (+0xe8) // src: guess - client.dll:0x820c27
    virtual int GetCharacterWidth(uint32_t hFont, int ch) = 0;                                           // slot 30 (+0xf0) // src: guess - client.dll:0x8b703a
    virtual void FmSlot31() = 0;
    virtual void FmSlot32() = 0;
    virtual void GetCharABCwide(uint32_t hFont, int ch, int& a, int& b, int& c) = 0;                     // slot 33 (+0x108) // src: guess - client.dll:0x87c8a4
    virtual void GetFontMetrics(void* pOutMetrics, int nFont) = 0;                                       // slot 34 (+0x110) // src: guess - client.dll:0x87c54a
    virtual void FmSlot35() = 0;
    virtual void FmSlot36() = 0;
    virtual void FmSlot37() = 0;
    virtual void ClearFontCache() = 0;                                                                   // slot 38 (+0x130) // src: guess - client.dll:0x8affc5
};

extern IFontManager* g_pFontManager; // src: client.dll:0x111bbf8
