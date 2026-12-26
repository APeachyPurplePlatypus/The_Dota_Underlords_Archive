// src: str "g_TimeOfDayEntity" @ client.dll:0xd62d70, "g_TimeOfDayKeyValues" @ 0xd62db0,
//      "g_GameTime" @ 0xd62da0, "g_IsToolObject" @ 0xd62eb8
// client.dll:0x277df0 (321 B)

#include <stddef.h>
#include <stdint.h>

#include "source2/vscript_binding_g15.h"

class IScriptVM {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual bool SetValue(void* hScope, const char* pszKey, const CScriptVariant& value) = 0;
};

// src: guess - binds TimeOfDay globals into a VScript scope
void InitTimeOfDayScriptScope(void* hScope, void* pUnused1, void* hKeyValues, void* pUnused2, void* pUnused3, IScriptVM* pVM) {
    (void)pUnused1;
    (void)pUnused2;
    (void)pUnused3;
    pVM->SetValue(hScope, "g_TimeOfDayEntity", ScriptHandle_t{ nullptr });
    pVM->SetValue(hScope, "g_TimeOfDayKeyValues", ScriptHandle_t{ hKeyValues });
    pVM->SetValue(hScope, "g_GameTime", 0.0f);
    pVM->SetValue(hScope, "g_IsToolObject", true);
}
