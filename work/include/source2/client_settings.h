#pragma once
#include "tier1/convar.h"
struct CUtlStringToken;

// src: guess - typed settings interface at client.dll:0x111bbd0.
// Slot 38 reads the same handle as text in SettingsEnum (0x1fd3f0).
// src: guess - SettingsEnumDropDown (0x1fda10) finds a handle via slot 37,
// then tests slot 34 for scope 3 to select split-screen slot zero.
class IClientSettings {
public:
    virtual void Unk_00() = 0;
    virtual void Unk_01() = 0;
    virtual void Unk_02() = 0;
    virtual void Unk_03() = 0;
    virtual void Unk_04() = 0;
    virtual void Unk_05() = 0;
    virtual void Unk_06() = 0;
    virtual void Unk_07() = 0;
    virtual void Unk_08() = 0;
    virtual void Unk_09() = 0;
    virtual void Unk_10() = 0;
    virtual void Unk_11() = 0;
    virtual void Unk_12() = 0;
    virtual void Unk_13() = 0;
    virtual void Unk_14() = 0;
    virtual void SetValue(uint64_t handle, int type, const void* value, CSplitScreenSlot slot) = 0;

    void Set(uint64_t handle, const bool& value, CSplitScreenSlot slot) {
        SetValue(handle, 0, &value, slot);
    }
    void Set(uint64_t handle, const float& value, CSplitScreenSlot slot) {
        SetValue(handle, 5, &value, slot);
    }

    virtual void Unk_16() = 0;
    virtual void SetString(uint64_t handle, const char* text, CSplitScreenSlot slot) = 0; // slot 17; guess: name, src: client.dll:0x1fd65b
    virtual void Unk_18() = 0;
    virtual void Unk_19() = 0;
    virtual void Unk_20() = 0;
    virtual void ResetToDefault(uint64_t handle, CSplitScreenSlot slot) = 0; // slot 21; guess: name, src: client.dll:0x20a732
    virtual void Unk_22() = 0;
    virtual void Unk_23() = 0;
    virtual void Unk_24() = 0;
    virtual void Unk_25() = 0;
    virtual void Unk_26() = 0;
    virtual void Unk_27() = 0;
    virtual void Unk_28() = 0;
    virtual void Unk_29() = 0;
    virtual void Unk_30() = 0;
    virtual void Unk_31() = 0;
    virtual void Unk_32() = 0;
    virtual int GetSettingType(uint64_t handle) = 0; // src: guess - client.dll:0x1fcd55, bool 0 or float 5
    virtual int GetSettingScope(uint64_t handle) = 0;
    virtual void Unk_35() = 0;
    virtual void Unk_36() = 0;
    virtual uint64_t FindSetting(CUtlStringToken nameToken, int index) = 0;
    virtual bool GetString(uint64_t handle, char* text, int size, CSplitScreenSlot slot) = 0;
    virtual bool GetDefaultString(uint64_t handle, char* text, int size) = 0; // slot 39; guess: name, src: client.dll:0x1fd5df
    virtual const void* GetValue(uint64_t handle, int type, CSplitScreenSlot slot) = 0;
};
extern IClientSettings* g_pClientSettings; // src: client.dll:0x111bbd0
