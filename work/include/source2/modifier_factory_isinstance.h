#pragma once
// src: RTTI (.?AV?$CModifierFactory@VCDAC_Modifier_...@@ in server.dll, 688x 70 B = 48,160 B);
//      imp:server.dll!__RTDynamicCast; disasm server.dll:0x1dd9e0..0x3f2ec0 (70 B, 19 insns).
// Canonical Source 2 IModifierFactory / CModifierFactory<T>::IsModifier header
// (CDAC_Modifier from dac_modifier.h).

#include "source2/dac_modifier.h"

class IModifierFactory {
public:
    virtual CDAC_Modifier* CreateNewModifier() = 0;
    // src: guess - slot 1, called by CModifierFactoryDictionary::DestroyModifier (0x2a4ef0).
    virtual void DestroyModifier(CDAC_Modifier* pModifier) = 0;
    virtual bool IsModifier(CDAC_Modifier* pModifier) = 0;
};

template <typename T>
class CModifierFactory : public IModifierFactory {
public:
    CDAC_Modifier* CreateNewModifier() override {
        auto* pModifier = new T;
        pModifier->m_pFactory = this;
        return pModifier;
    }

    void DestroyModifier(CDAC_Modifier* pModifier) override;

    // CDAC_Modifier +0x10 holds the factory that created it (dac_modifier.h m_pFactory).
    bool IsModifier(CDAC_Modifier* pModifier) override {
        if (pModifier->m_pFactory) {
            return pModifier->m_pFactory == this;
        }
        return dynamic_cast<T*>(pModifier) != nullptr;
    }
};
