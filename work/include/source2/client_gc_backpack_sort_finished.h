#pragma once
// src: RTTI (.?AVCGBackpackSortFinished@@ in client.dll:0x8f3190)
// Canonical Source 2 CGBackpackSortFinished header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

class IBackpackInventoryUI {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void NotifySortComplete(int32_t nEvent, uint32_t nParam, int32_t nZero); // slot 15 (+0x78)
};

class IBackpackGCClient {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual IBackpackInventoryUI* GetInventoryUI(); // slot 43 (+0x158)

    uint8_t m_Opaque08[0x98]; // +0x08..+0xa0 // RULE-EXCEPTION: filler-member, opaque inventory manager fields before m_bSortInProgress (+0xa0)
    bool m_bSortInProgress;   // +0xa0 (0x10af020 = 0x10aef80 + 0xa0)

    void OnSortFinished(uint32_t nParam) {
        m_bSortInProgress = false;
        GetInventoryUI()->NotifySortComplete(4, nParam, 0);
    }
};
static_assert(offsetof(IBackpackGCClient, m_bSortInProgress) == 0xa0, "m_bSortInProgress");

extern IBackpackGCClient g_BackpackGCClient; // src: client.dll:0x10aef80
extern const uint32_t g_nBackpackSortParam;  // src: client.dll:0xeade10

class CGBackpackSortFinished {
public:
    virtual ~CGBackpackSortFinished() {}
    bool BHandleMessage(void* pMsg); // src: client.dll:0x8f3190
};
