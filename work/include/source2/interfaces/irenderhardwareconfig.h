#pragma once
// src: build 552 librendersystemvulkan.dylib / librendersystemempty.dylib CRenderHardwareConfig
//      (87 slots, RTTI verified) ("RenderHardwareConfig002").
//      Binary anchors verified in librendersystemvulkan.dylib + client.dll:0x111bd20:
//        slot 4  (+0x20):  returns int [this+0x4fc] (GetDXSupportLevel)
//        slot 5  (+0x28):  returns int [this+0x500] (GetMaxDXSupportLevel)
//        slot 25 (+0xc8):  returns bool ([this+0x2c8] >> 28) & 1
//        slot 26 (+0xd0):  returns bool ([this+0x2c8] >> 30) & 1
//        slot 27 (+0xd8):  checks "-disallowhwmorph" and slot 11 > 96 (SupportsHardwareMorph)
//        slot 31 (+0xf8):  returns float (0.0f on Vulkan/Empty)
//        slot 32 (+0x100): returns float (0.0f on Vulkan/Empty)
//        slot 48 (+0x180): "-adapter" / "-force_recommend_gl"
//        slot 50 (+0x190): "Invalid rendersystem %d"
//        slot 51 (+0x198): "<invalid %d>"
//        slot 52 (+0x1a0): "Vulkan" / "-vulkan"
//        slot 66 (+0x210): returns bool ([this+0x594] >> 1) & 1 (4 blocked fns / 45.8 KB)
//        slot 70 (+0x230): returns bool ([this+0x594] >> 2) & 1 (4 blocked fns / 42.8 KB)

#include <stdint.h>

class IRenderHardwareConfig {
public:
    virtual void RHC_Slot0() = 0;
    virtual void RHC_Slot1() = 0;
    virtual void RHC_Slot2() = 0;
    virtual void RHC_Slot3() = 0;
    virtual int GetDXSupportLevel() const = 0;                      // slot 4 (+0x20) // src: guess - returns dword [this+0x4fc]
    virtual int GetMaxDXSupportLevel() const = 0;                   // slot 5 (+0x28) // src: guess - returns dword [this+0x500]
    virtual void RHC_Slot6() = 0;
    virtual void RHC_Slot7() = 0;
    virtual void RHC_Slot8() = 0;
    virtual void RHC_Slot9() = 0;
    virtual void RHC_Slot10() = 0;
    virtual int GetFeatureLevel() const = 0;                        // slot 11 (+0x58) // src: guess - compared > 0x60 in slot 27
    virtual void RHC_Slot12() = 0;
    virtual void RHC_Slot13() = 0;
    virtual void RHC_Slot14() = 0;
    virtual void RHC_Slot15() = 0;
    virtual void RHC_Slot16() = 0;
    virtual void RHC_Slot17() = 0;
    virtual void RHC_Slot18() = 0;
    virtual void RHC_Slot19() = 0;
    virtual void RHC_Slot20() = 0;
    virtual void RHC_Slot21() = 0;
    virtual void RHC_Slot22() = 0;
    virtual void RHC_Slot23() = 0;
    virtual void RHC_Slot24() = 0;
    virtual bool SupportsFeatureBit28() const = 0;                  // slot 25 (+0xc8) // src: guess - ([this+0x2c8] >> 28) & 1
    virtual bool SupportsFeatureBit30() const = 0;                  // slot 26 (+0xd0) // src: guess - ([this+0x2c8] >> 30) & 1
    virtual bool SupportsHardwareMorph() const = 0;                 // slot 27 (+0xd8) // src: guess - "-disallowhwmorph"
    virtual void RHC_Slot28() = 0;
    virtual void RHC_Slot29() = 0;
    virtual void RHC_Slot30() = 0;
    virtual float GetShadowDepthBias() const = 0;                   // slot 31 (+0xf8) // src: guess - returns 0.0f on Vulkan
    virtual float GetShadowSlopeScaleDepthBias() const = 0;         // slot 32 (+0x100) // src: guess - returns 0.0f on Vulkan
    virtual void RHC_Slot33() = 0;
    virtual void RHC_Slot34() = 0;
    virtual void RHC_Slot35() = 0;
    virtual void RHC_Slot36() = 0;
    virtual void RHC_Slot37() = 0;
    virtual void RHC_Slot38() = 0;
    virtual void RHC_Slot39() = 0;
    virtual void RHC_Slot40() = 0;
    virtual void RHC_Slot41() = 0;
    virtual void RHC_Slot42() = 0;
    virtual void RHC_Slot43() = 0;
    virtual void RHC_Slot44() = 0;
    virtual void RHC_Slot45() = 0;
    virtual void RHC_Slot46() = 0;
    virtual void RHC_Slot47() = 0;
    virtual int GetRecommendedRenderSystem() const = 0;             // slot 48 (+0x180) // src: guess - "-adapter" / "-force_recommend_gl"
    virtual void RHC_Slot49() = 0;
    virtual const char* GetRenderSystemName(int nSystem) const = 0; // slot 50 (+0x190) // src: guess - "Invalid rendersystem %d"
    virtual const char* GetRenderSystemShortName(int nSystem) const = 0; // slot 51 (+0x198) // src: guess - "<invalid %d>"
    virtual bool IsRenderSystemAvailable(int nSystem) const = 0;    // slot 52 (+0x1a0) // src: guess - "Vulkan" / "-vulkan"
    virtual void RHC_Slot53() = 0;
    virtual void RHC_Slot54() = 0;
    virtual void RHC_Slot55() = 0;
    virtual void RHC_Slot56() = 0;
    virtual void RHC_Slot57() = 0;
    virtual void RHC_Slot58() = 0;
    virtual void RHC_Slot59() = 0;
    virtual void RHC_Slot60() = 0;
    virtual void RHC_Slot61() = 0;
    virtual void RHC_Slot62() = 0;
    virtual void RHC_Slot63() = 0;
    virtual void RHC_Slot64() = 0;
    virtual void RHC_Slot65() = 0;
    virtual bool SupportsRenderFlagBit1() const = 0;                // slot 66 (+0x210) // src: guess - ([this+0x594] >> 1) & 1
    virtual void RHC_Slot67() = 0;
    virtual void RHC_Slot68() = 0;
    virtual void RHC_Slot69() = 0;
    virtual bool SupportsRenderFlagBit2() const = 0;                // slot 70 (+0x230) // src: guess - ([this+0x594] >> 2) & 1
};

extern IRenderHardwareConfig* g_pRenderHardwareConfig; // src: client.dll:0x111bd20
