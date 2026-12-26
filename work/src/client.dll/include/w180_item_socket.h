#pragma once
// src: RTTI .?AVIItemSocket@@ (vtable client.dll 0xeadc60, 27 slots, slot 0 = ~IItemSocket 0x8db990)
// src: RTTI .?AV?$TItemSocket@VCProtoItemSocket_{Empty,Strange,Spectator,AssetModifier,Effect,Color,Autograph}@@@@
//      (vtables client.dll 0xeaa708, 0xea9ed0, 0xea9b30, 0xeaa198, 0xeaa538, 0xeaa368, 0xea9d00)
// src: str "gem quality" (client.dll 0xeb5a90), "gem not removable" (client.dll 0xeaf3e0)
// Proto: work/protos/econ_gcmessages.proto (CProtoItemSocket, CProtoItemSocket_*); generated
//        header work/protos/gen/econ_gcmessages.pb.h.
//
// Item socket interface and the TItemSocket<TProto> implementation template. Every IItemSocket
// slot is listed with the TItemSocket<CProtoItemSocket_Empty> implementation it resolves to
// (client.dll addresses). Names marked "guess:" describe what that implementation does; the real
// names are not in the binary.

#include <stdint.h>
#include <string>

#include "econ_gcmessages.pb.h"
#include "w180_econ_item_schema.h"

// Gem definition index returned by value from the socket (4-byte value class).
struct ItemDefIndex_t {  // guess: name
    uint32_t m_unDefIndex;
};

class IItemSocket {
public:
    virtual ~IItemSocket() {}                                                // slot 0  0x916c70 / 0x8db990
    virtual IItemSocket* Clone() const = 0;                                  // slot 1  0x920380 (new socket, copy proto)
    virtual bool BParseFromText(const std::string& sText) = 0;              // slot 2  0x91ff40 guess: TextFormat::ParseFromString
    virtual bool BPrintToText(std::string* pOut) const = 0;                  // slot 3  0x91ff30 guess: TextFormat::PrintToString
    virtual bool BParseFromString(const std::string& sData) = 0;            // slot 4  0x91ff20 guess: MessageLite::ParseFromString
    virtual bool BSerializeToString(std::string* pOut) const = 0;            // slot 5  0x91ff10 guess: MessageLite::SerializeToString
    virtual void FormatSocketName(void* pOut, void* pLocalize) const = 0;    // slot 6  0x91fb20 guess: "Econ_Socket_%s_Name"
    virtual void FormatSocketDesc(void* pOut, void* pLocalize) const = 0;    // slot 7  0x91fab0 guess: "Econ_Socket_%s_Desc"
    virtual void GetSocketName(void* pOut, void* pLocalize) const = 0;       // slot 8  0x923740 guess: "#Econ_Socket_Empty_*"
    virtual void GetSocketDescription(void* pOut, void* pLocalize) const = 0; // slot 9 0x9235a0 guess: gem def lookup
    virtual bool IsEmptySocket() const = 0;                                  // slot 10 0x74440 (CItemSocket_Empty: true) guess
    virtual uint32_t GetRequiredType() const = 0;                            // slot 11 0x920360 socket().required_type()
    virtual void SetRequiredType(uint32_t unType) = 0;                       // slot 12 0x9202b0
    virtual int GetRequiredHeroID() const = 0;                               // slot 13 0x742a0 (returns 0) guess
    virtual void OnSocketChanged() = 0;                                      // slot 14 0x74100 (empty) guess
    virtual int GetRequiredItemSlot() const = 0;                             // slot 15 0x920270 socket().required_item_slot() lookup
    virtual void SetRequiredItemSlot(int iSlot) = 0;                         // slot 16 0x9201a0
    virtual bool IsTradable() const = 0;                                     // slot 17 0x920180 !socket().not_tradable()
    virtual void SetIsTradable(bool bTradable) = 0;                          // slot 18 0x9200d0
    virtual int GetSocketType() const = 0;                                   // slot 19 0x293c90 (Empty: 4) guess
    virtual ItemDefIndex_t GetGemDefIndex() const = 0;                       // slot 20 0x9200b0 socket().gem_def_index()
    virtual void SetGemDefIndex(ItemDefIndex_t unDefIndex) = 0;              // slot 21 0x920000
    virtual const char* GetSocketTypeName() const = 0;                       // slot 22 pure; CItemSocket_Empty 0x8dff40 "Empty"
    virtual std::string GetProtoTypeName() const = 0;                        // slot 23 0x91f9a0 guess: Message::GetTypeName
    virtual int GetGemQuality() const = 0;                                   // slot 24 0x923a80 "gem quality"
    virtual void UpdateSocketVisuals() const = 0;                            // slot 25 0x74100 (empty) guess
    virtual bool IsGemNotRemovable() const = 0;                              // slot 26 0x91f830 "gem not removable"
};

template <class TProto>
class TItemSocket : public IItemSocket {
public:
    virtual ItemDefIndex_t GetGemDefIndex() const override {
        ItemDefIndex_t index = { m_Proto.socket().gem_def_index() };
        return index;
    }
    virtual int GetGemQuality() const override;
    virtual bool IsGemNotRemovable() const override;

protected:
    TProto m_Proto;  // +0x08 guess: name
};

template <class TProto>
int TItemSocket<TProto>::GetGemQuality() const {
    const CEconItemDefinition* pGemDef = GetItemSchema()->GetItemDefinition(GetGemDefIndex().m_unDefIndex);
    if (!pGemDef) {
        return -1;
    }

    static CSchemaAttributeDefHandle pAttr_GemQuality("gem quality");
    uint32_t unQuality;
    if (FindAttribute(pGemDef, pAttr_GemQuality, &unQuality)) {
        return unQuality;
    }
    return -1;
}

// One "gem not removable" handle shared by every socket type: the slot-26 bodies of all seven
// TItemSocket<> instantiations are a single function in the binary (client.dll 0x91f830,
// server.dll 0x9c9540), so the static cannot live in the template member itself.
inline bool IsGemDefNotRemovable(const CEconItemDefinition* pGemDef) {  // guess: name
    static CSchemaAttributeDefHandle pAttr_GemNotRemovable("gem not removable");
    return FindAttribute(pGemDef, pAttr_GemNotRemovable);
}

template <class TProto>
bool TItemSocket<TProto>::IsGemNotRemovable() const {
    const CEconItemDefinition* pGemDef = GetItemSchema()->GetItemDefinition(GetGemDefIndex().m_unDefIndex);
    if (pGemDef) {
        return IsGemDefNotRemovable(pGemDef);
    }
    return false;
}
