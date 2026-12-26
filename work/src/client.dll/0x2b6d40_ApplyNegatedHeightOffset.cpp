// src: client.dll:0x2b6d40 (83 B); callee 0x2b8450; globals 0x1131fc8, 0x1173678.
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

struct ViewOffset_t {
    float x;
    float y;
    float z;
};

class IOffsetSink {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void SetOffset(const ViewOffset_t* pOffset); // slot 24 (+0xc0)
};

struct NodeResult_t {
    void* m_pReserved;   // +0x00 // RULE-EXCEPTION: filler-member, opaque node prefix
    IOffsetSink* m_pSink; // +0x08
};
static_assert(offsetof(NodeResult_t, m_pSink) == 0x08, "m_pSink");

class INodeProvider {
public:
    NodeResult_t* GetNode(int nIndex, int nFlags); // client.dll:0x2b8450
};

struct HeightSource_t {
    uint8_t m_aPrefix[0x54]; // +0x00..+0x53 // RULE-EXCEPTION: filler-member, opaque source prefix
    float m_flHeight;        // +0x54
};
static_assert(offsetof(HeightSource_t, m_flHeight) == 0x54, "m_flHeight");

extern INodeProvider* g_pNodeProvider;   // client.dll:0x1131fc8
extern HeightSource_t* g_pHeightSource;  // client.dll:0x1173678

// src: guess - apply negated height offset to node sink if present (client.dll:0x2b6d40)
void ApplyNegatedHeightOffset() {
    IOffsetSink* pSink = g_pNodeProvider->GetNode(0, 0)->m_pSink;
    if (pSink != nullptr) {
        float flZ = -g_pHeightSource->m_flHeight;
        ViewOffset_t offset = { 0.0f, 0.0f, flZ };
        pSink->SetOffset(&offset);
    }
}
