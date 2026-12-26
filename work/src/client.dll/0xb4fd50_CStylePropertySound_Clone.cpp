// src: RTTI (.?AVCStyleProperty@panorama@@, vtable client.dll:0xcc7410;
//      .?AVCStylePropertySound@panorama@@, vtable client.dll:0xccbd08;
//      .?AVCStylePropertyEntranceSound@panorama@@, vtable client.dll:0xccbf68;
//      .?AVCStylePropertyExitSound@panorama@@, vtable client.dll:0xccc070);
//      str "sound" (factory registrar client.dll:0x06cca0 -> clone 0xb4fd50),
//      str "sound-out" (factory registrar client.dll:0x06cd00 -> clone 0xb4fdc0).
// guess: static callback name Clone on CStylePropertyEntranceSound / CStylePropertyExitSound,
//        symbol global names g_SymSound / g_SymSoundOut.
// Canonical panorama recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"

namespace panorama {

// src: RTTI (.?AVCStyleSymbol@panorama@@, 1-byte style property symbol ID)
class CStyleSymbol {
public:
    uint8_t m_nId;
};
static_assert(sizeof(CStyleSymbol) == 0x01, "CStyleSymbol size");

extern CStyleSymbol g_SymSound;    // src: client.dll:0x1122c3c (str "sound")
extern CStyleSymbol g_SymSoundOut; // src: client.dll:0x1122b0f (str "sound-out")

// src: RTTI (.?AVCStyleProperty@panorama@@, vtable client.dll:0xcc7410, sizeof 0x10)
class CStyleProperty {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    virtual ~CStyleProperty() {}

    explicit CStyleProperty(CStyleSymbol sym) : m_eSym(sym), m_bImportant(false) {}

    CStyleSymbol m_eSym; // +0x08
    bool m_bImportant;   // +0x09
};
static_assert(sizeof(CStyleProperty) == 0x10, "CStyleProperty size");

// src: RTTI (.?AVCStylePropertySound@panorama@@, vtable client.dll:0xccbd08, sizeof 0x28)
class CStylePropertySound : public CStyleProperty {
public:
    explicit CStylePropertySound(CStyleSymbol sym) : CStyleProperty(sym) {}
    CStylePropertySound(const CStylePropertySound& rhs); // src: client.dll:0xb4df50

    CUtlVector<CUtlString> m_vecSounds; // +0x10..+0x28
};
static_assert(offsetof(CStylePropertySound, m_vecSounds) == 0x10, "CStylePropertySound::m_vecSounds");
static_assert(sizeof(CStylePropertySound) == 0x28, "CStylePropertySound size");

// src: RTTI (.?AVCStylePropertyEntranceSound@panorama@@, vtable client.dll:0xccbf68, sizeof 0x28)
class CStylePropertyEntranceSound : public CStylePropertySound {
public:
    CStylePropertyEntranceSound() : CStylePropertySound(g_SymSound) {}
    CStylePropertyEntranceSound(const CStylePropertyEntranceSound& rhs) : CStylePropertySound(rhs) {}

    // src: guess - CStylePropertyFactory clone callback for "sound" (client.dll:0xb4fd50, 111 B)
    static CStyleProperty* Clone(const CStyleProperty* pSrc);
};
static_assert(sizeof(CStylePropertyEntranceSound) == 0x28, "CStylePropertyEntranceSound size");

// src: RTTI (.?AVCStylePropertyExitSound@panorama@@, vtable client.dll:0xccc070, sizeof 0x28)
class CStylePropertyExitSound : public CStylePropertySound {
public:
    CStylePropertyExitSound() : CStylePropertySound(g_SymSoundOut) {}
    CStylePropertyExitSound(const CStylePropertyExitSound& rhs) : CStylePropertySound(rhs) {}

    // src: guess - CStylePropertyFactory clone callback for "sound-out" (client.dll:0xb4fdc0, 111 B)
    static CStyleProperty* Clone(const CStyleProperty* pSrc);
};
static_assert(sizeof(CStylePropertyExitSound) == 0x28, "CStylePropertyExitSound size");

// client.dll:0xb4fd50 (111 B)
CStyleProperty* CStylePropertyEntranceSound::Clone(const CStyleProperty* pSrc) {
    CStylePropertyEntranceSound* pCopy = new CStylePropertyEntranceSound();
    return ::new (pCopy) CStylePropertyEntranceSound(*static_cast<const CStylePropertyEntranceSound*>(pSrc));
}

// client.dll:0xb4fdc0 (111 B)
CStyleProperty* CStylePropertyExitSound::Clone(const CStyleProperty* pSrc) {
    CStylePropertyExitSound* pCopy = new CStylePropertyExitSound();
    return ::new (pCopy) CStylePropertyExitSound(*static_cast<const CStylePropertyExitSound*>(pSrc));
}

} // namespace panorama
