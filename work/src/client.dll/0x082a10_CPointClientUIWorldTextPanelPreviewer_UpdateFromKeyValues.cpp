// src: RTTI (.?AVCPointClientUIWorldTextPanelPreviewer@@, .?AVCPointWorldTextPreviewer@@ in client.dll)
//      client.dll:0x082a10 (555 B, vtable slot for preview key-value update).
//      Reads horizontal_align (0xf8803c47), vertical_align (0xa24c8d16), and orientation (0xb470c573)
//      from CEntityKeyValues and maps them onto PointWorldTextDesc justification/reorient modes.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_point_world_text_previewer.h"
#include "source2/entity_common.h"

extern void PointWorldTextPreviewer_UpdateFromKeyValues(CPointWorldTextPreviewer* pThis, CEntityKeyValues* pKV); // src: client.dll:0x87d3e0
extern const CEntityKeyValues::KeyValueInfo_t g_NullEntityKeyValue;                                              // src: client.dll:0x1190d60
extern bool EntityKeyValueToInt(const CEntityKeyValues::KeyValueInfo_t* pValue, int32_t* pOut);                  // src: client.dll:0x0884b0

static inline int FindEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == nKeyHash) {
            return i;
        }
    }
    return -1;
}

static inline const CEntityKeyValues::KeyValueInfo_t& GetEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    int nIndex = FindEntityKeyValue(pKV, nKeyHash);
    return (nIndex >= 0) ? pKV->m_Values[nIndex] : g_NullEntityKeyValue;
}

static inline int32_t GetEntityKeyValueInt(CEntityKeyValues* pKV, uint32_t nKeyHash, int32_t nDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, nKeyHash);
    int32_t nValue;
    if (value.m_nType != 0 && EntityKeyValueToInt(&value, &nValue)) {
        return nValue;
    }
    return nDefault;
}

class CPointClientUIWorldTextPanelPreviewer : public CPointWorldTextPreviewer {
public:
    void UpdateFromKeyValues(CEntityKeyValues* pKV);
};

// src: RTTI - CPointClientUIWorldTextPanelPreviewer::UpdateFromKeyValues (client.dll:0x082a10, 555 B)
void CPointClientUIWorldTextPanelPreviewer::UpdateFromKeyValues(CEntityKeyValues* pKV) {
    PointWorldTextPreviewer_UpdateFromKeyValues(this, pKV);

    switch (GetEntityKeyValueInt(pKV, 0xf8803c47u, 0)) {
        case 0:
            m_DescData14.m_nJustifyHorizontal = 0;
            break;
        case 1:
            m_DescData14.m_nJustifyHorizontal = 1;
            break;
        case 2:
            m_DescData14.m_nJustifyHorizontal = 2;
            break;
        default:
            break;
    }

    switch (GetEntityKeyValueInt(pKV, 0xa24c8d16u, 0)) {
        case 0:
            m_DescData14.m_nJustifyVertical = 0;
            break;
        case 1:
            m_DescData14.m_nJustifyVertical = 1;
            break;
        case 2:
            m_DescData14.m_nJustifyVertical = 2;
            break;
        default:
            break;
    }

    switch (GetEntityKeyValueInt(pKV, 0xb470c573u, 0)) {
        case 0:
            m_DescData14.m_nReorientMode = 0;
            break;
        case 1:
        case 2:
            m_DescData14.m_nReorientMode = 1;
            break;
        default:
            break;
    }
}
