// src: RTTI ?$CModifierFactory@VCDAC_Modifier_Assassin_WolfLeap@@ (server.dll @ 0x1dd870, 70 B)
// Template twin family: 691x 70 B = 48,370 B in server.dll.
#include <stdint.h>

class CDAC_Modifier;

class IModifierFactory {
public:
    virtual ~IModifierFactory() {}
    virtual CDAC_Modifier* CreateNewModifier() = 0;
    virtual bool IsModifier(CDAC_Modifier* pModifier) = 0;
};

class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier() {}
    void* m_pUnknown08;           // +0x08
    IModifierFactory* m_pFactory; // +0x10
};

class CDAC_Modifier_Assassin_WolfLeap : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Assassin_WolfLeap() {}
};

template <typename T>
class CModifierFactory : public IModifierFactory {
public:
    CDAC_Modifier* CreateNewModifier() override {
        return nullptr;
    }

    bool IsModifier(CDAC_Modifier* pModifier) override {
        if (pModifier->m_pFactory != nullptr) {
            return pModifier->m_pFactory == this;
        }
        return dynamic_cast<T*>(pModifier) != nullptr;
    }
};

template class CModifierFactory<CDAC_Modifier_Assassin_WolfLeap>;
