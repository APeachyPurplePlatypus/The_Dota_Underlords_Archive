#pragma once
// src: RTTI (.?AVCDAC_UI_FriendPicker@@ in client.dll:0x145100)
// Canonical Source 2 CDAC_UI_FriendPicker header (client.dll).

#include <stddef.h>
#include <stdint.h>

class IFriendPickerCallableBase {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void DeleteThis(bool bDeallocate); // slot 4 (+0x20)
};

struct CFriendPickerFunction {
    uint8_t m_Storage[0x38];             // +0x00..+0x38 // RULE-EXCEPTION: filler-member, inline std::function small-buffer storage before _Ptrs[7] (+0x38)
    IFriendPickerCallableBase* m_pImpl;  // +0x38

    ~CFriendPickerFunction() {
        if (m_pImpl) {
            m_pImpl->DeleteThis(m_pImpl != static_cast<void*>(this));
            m_pImpl = nullptr;
        }
    }
};
static_assert(offsetof(CFriendPickerFunction, m_pImpl) == 0x38, "CFriendPickerFunction::m_pImpl");
static_assert(sizeof(CFriendPickerFunction) == 0x40, "CFriendPickerFunction size");

class CDAC_UI_FriendPickerBase {
public:
    virtual ~CDAC_UI_FriendPickerBase(); // src: client.dll:0xaf5df0

    uint8_t m_Opaque08[0x18]; // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque Panorama CPanel2D base layout
};
static_assert(sizeof(CDAC_UI_FriendPickerBase) == 0x20, "CDAC_UI_FriendPickerBase size");

class CDAC_UI_FriendPicker : public CDAC_UI_FriendPickerBase {
public:
    virtual ~CDAC_UI_FriendPicker() override; // src: client.dll:0x145100

    CFriendPickerFunction m_fnOnSelect; // +0x20..+0x60
};
static_assert(offsetof(CDAC_UI_FriendPicker, m_fnOnSelect) == 0x20, "CDAC_UI_FriendPicker::m_fnOnSelect");
static_assert(sizeof(CDAC_UI_FriendPicker) == 0x60, "CDAC_UI_FriendPicker size");
