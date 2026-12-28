#pragma once
// What an entity keeps for prediction: its data as last received and the predicted frames, both packed.
// src: RTTI .?AVCPredictionCopyPackedData@@ (client.dll:0x3232f0); client.dll:0x323150, 0x7caf87, 0x7cc560
#include "predictioncopy.h"
#include "tier1/utlbuffer.h"

struct PackedBlockEntry_t { // src: guess - allocated block descriptor in CPredictionCopyPackedData
    datamap_t* m_pMap;      // +0x00
    int32_t m_nOffset;      // +0x08
};
static_assert(sizeof(PackedBlockEntry_t) == 0x10, "PackedBlockEntry_t size");

class CPredictionCopyPackedData : public IPredictionCopyable {
public:
    void* AllocBlock(int32_t nBytes, datamap_t* pMap, bool bInitStrings); // src: guess - client.dll:0x323150

    int32_t m_nIndex;                        // +0x08
    CUtlString m_strName;                    // +0x10
    CUtlBuffer m_Buf;                        // +0x18
    CUtlVector<PackedBlockEntry_t> m_Blocks; // +0x58
    uint8_t m_Opaque70[0x28];                // +0x70 // RULE-EXCEPTION: filler-member, not read by the code here
};
static_assert(offsetof(CPredictionCopyPackedData, m_Buf) == 0x18, "m_Buf");
static_assert(offsetof(CPredictionCopyPackedData, m_Blocks) == 0x58, "m_Blocks");
static_assert(sizeof(CPredictionCopyPackedData) == 0x98, "CPredictionCopyPackedData size"); // client.dll:0x7cb34d

enum { SLOT_ORIGINALDATA = -1 }; // public Source SDK c_baseentity.h

// guess: name. What an entity keeps for the prediction copies; 0xd0 bytes, made in client.dll:0x7caf87.
class CPredictionEntityData {
public:
    ~CPredictionEntityData(); // src: client.dll:0x323400
    CPredictionCopyPackedData* GetPredictedFrame(int framenumber, bool bCreate); // src: client.dll:0x3238b0; public Source SDK, there without the second argument
    CPredictionCopyPackedData* GetPredictedFrame(int framenumber) { return framenumber < m_Frames.Count() ? m_Frames[framenumber] : nullptr; }

    datamap_t* m_pPredDescMap;                     // +0x00
    CPredictionCopyPackedData m_OriginalData;      // +0x08
    CUtlVector<CPredictionCopyPackedData*> m_Frames; // +0xa0
    void* m_pUnkB8[3];                             // +0xb8 use not known
};
static_assert(sizeof(CPredictionEntityData) == 0xd0, "CPredictionEntityData size");
