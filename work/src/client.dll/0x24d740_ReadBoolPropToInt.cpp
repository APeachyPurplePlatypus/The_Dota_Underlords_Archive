// src: guess - reads bool property from context via descriptor field id and stores as int32 (client.dll:0x24d740, 68 B)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

struct PropDesc_24d740 {
    uint8_t m_Opaque00[0x14]; // +0x00..+0x14 // RULE-EXCEPTION: filler-member, opaque descriptor prefix
    uint16_t m_nFieldId;      // +0x14
};
static_assert(offsetof(PropDesc_24d740, m_nFieldId) == 0x14, "m_nFieldId offset");

class IPropContext_24d740 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
    virtual void ReadBoolProp(bool* pOut, int nFieldId, int nIndex); // slot 38 (+0x130)
};

class CBoolPropReader_24d740 {
public:
    int32_t* m_pOutValue;     // +0x00
    uint64_t m_nReserved08;   // +0x08
    PropDesc_24d740* m_pDesc; // +0x10

    void Read(IPropContext_24d740* pCtx, uint16_t nIndex);
};
static_assert(offsetof(CBoolPropReader_24d740, m_pDesc) == 0x10, "m_pDesc offset");

void CBoolPropReader_24d740::Read(IPropContext_24d740* pCtx, uint16_t nIndex) {
    bool bValue = false;
    pCtx->ReadBoolProp(&bValue, m_pDesc->m_nFieldId, nIndex);
    *m_pOutValue = (bValue != false);
}
