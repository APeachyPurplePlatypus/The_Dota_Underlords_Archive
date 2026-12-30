#pragma once
// src: build 552 liblocalize.dylib CLocalize (82 slots, RTTI verified) + public Source 2 SDK
//      public/localize/ilocalize.h ("Localize_001").
//      __PRETTY_FUNCTION__ & call-site anchors verified in liblocalize.dylib + client.dll:0x111bbe8:
//        slot 15 (+0x78): FindLocalizedToken / FindUTF8 (takes const char*, returns const char* - 18 blocked fns / 35.6 KB)
//        slot 17 (+0x88): Find(const char*) -> calls slot 24 FindIndex (+0xc0), returns const char* or nullptr (24 blocked fns / 35.2 KB)
//        slot 18 (+0x90): virtual const char* CLocalize::FindSafe(const char*)
//        slot 19 (+0x98): FindAsWString(const char*) -> calls slot 24 FindIndex (+0xc0), returns const wchar_t* or nullptr
//        slot 20 (+0xa0): virtual const wchar_t* CLocalize::FindSafeAsWString(const char*)
//        slot 24 (+0xc0): FindIndex(const char*) -> LocalizeStringIndex_t (0xFFFFFFFF if not found)
//        slot 47 (+0x178): FormatNumber ("<invalid precision %d>", "LOC_Number_NegativeSign")
//        slot 48 (+0x180): FormatCurrencyToBuffer (Windows client.dll:0x0e61fd)
//        slot 49 (+0x188): FormatCurrency ("<invalid currency %d>")
//        slot 53 (+0x1a8): GetLanguageName ("-textlanguage", "english")

#include <stddef.h>
#include <stdint.h>
#include "iapp_system.h"
#include "../tier0/bufferstring.h"

typedef uint32_t LocalizeStringIndex_t;

class ILocalize : public IAppSystem {
public:
    virtual void LocSlot11() = 0;
    virtual void LocSlot12() = 0;
    virtual bool AddFile(const char* fileName, const char* pPathID = nullptr, bool bIncludeFallback = false) = 0; // slot 13 (+0x68) // src: guess - "%language%" / "-all_languages"
    virtual void LocSlot14() = 0;
    virtual const char* FindAndFormatToken(const char* tokenName) = 0;                                             // slot 15 (+0x78) // src: guess - client.dll:0xb63ac, 0xc2a0d (const char* -> const char*)
    virtual void LocSlot16() = 0;
    virtual const char* Find(const char* tokenName) = 0;                                                           // slot 17 (+0x88)
    virtual const char* FindSafe(const char* tokenName) = 0;                                                       // slot 18 (+0x90)
    virtual const wchar_t* FindAsWString(const char* tokenName) = 0;                                               // slot 19 (+0x98)
    virtual const wchar_t* FindSafeAsWString(const char* tokenName) = 0;                                           // slot 20 (+0xa0)
    virtual void LocSlot21() = 0;
    virtual void LocSlot22() = 0;
    virtual void LocSlot23() = 0;
    virtual LocalizeStringIndex_t FindIndex(const char* tokenName) = 0;                                            // slot 24 (+0xc0)
    virtual void LocSlot25() = 0;
    virtual void LocSlot26() = 0;
    virtual void LocSlot27() = 0;
    virtual void LocSlot28() = 0;
    virtual void LocSlot29() = 0;
    virtual void LocSlot30() = 0;
    virtual void LocSlot31() = 0;
    virtual void LocSlot32() = 0;
    // slot 33 (+0x108): CLocalizationProvider::ConstructString client.dll:0x8db910 passes its variable arguments on. guess: name (public SDK role)
    virtual void ConstructStringVArgs(CBufferString* pOut, const char* pszFormat, int nArgs, va_list argList, bool bUnk) = 0;
    virtual void LocSlot34() = 0;
    virtual void LocSlot35() = 0;
    virtual void LocSlot36() = 0;
    virtual void LocSlot37() = 0;
    virtual void LocSlot38() = 0;
    virtual void ConstructStringUTF8(char* pOut, int nOutBytes, const char* pszToken, void* pVars) = 0;            // slot 39 (+0x138) // src: guess - "[unknown string]"
    virtual void FormatDate(CBufferString& strOut, int nFlags, uint64_t nTime, bool bLocalTime) = 0;               // slot 40 (+0x140) // src: server.dll:0x3f148e, client.dll:0x2b186e; guess: name
    virtual void LocSlot41() = 0;
    virtual void LocSlot42() = 0;
    virtual void LocSlot43() = 0;
    virtual void LocSlot44() = 0;
    virtual void LocSlot45() = 0;
    virtual void LocSlot46() = 0;
    virtual void FormatNumber(char* pOut, int nOutBytes, double flVal, int nPrecision, bool bGroup) = 0;           // slot 47 (+0x178) // src: guess - "<invalid precision %d>"
    // src: guess - Windows slot 48 formats an item price in the wallet currency at client.dll:0x0e61fd.
    virtual void FormatCurrencyToBuffer(CBufferString* pOut, uint32_t unAmount, int eCurrency, int nPrecision, bool bGroup) = 0;
    virtual void FormatCurrency(char* pOut, int nOutBytes, int64_t nAmount, int nCurrency, bool bUnk) = 0;         // slot 49 (+0x188) // src: guess - "<invalid currency %d>"
    virtual void LocSlot50() = 0;
    virtual void LocSlot51() = 0;
    virtual const char* GetLanguageName() = 0;                                                                     // slot 52 (+0x1a0) // guess: name; "english" - client.dll:0x206d20
    virtual int GetLanguage() = 0;                                                                                 // slot 53 (+0x1a8) // guess: name; ELanguage, compared with 27 - client.dll:0x206d29
};

extern ILocalize* g_pLocalize; // src: client.dll:0x111bbe8, server.dll:0x12542e8
