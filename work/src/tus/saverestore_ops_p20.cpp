// src: RTTI (.?AVCEventsSaveDataOps@@, .?AVCAttributeDictSaveDataOps@@,
//            .?AVCEventQueue_SaveRestoreBlockHandler@@ in server.dll & client.dll).
// Reconstructed Source 2 SaveRestore Ops & Schema Binding Accessors TU.

#include "source2/saverestore_ops_p20.h"

// 1. CEventsSaveDataOps::Save (server:0xb34830 / client:0xa6b120, 3ch, 254 B x2)
void CEventsSaveDataOpsIO::Save(const EventsSaveFieldInfo_t& fieldInfo, IEventsSave* pSave) {
    uint8_t* pCur = static_cast<uint8_t*>(fieldInfo.m_pField);
    uint16_t nFields = fieldInfo.m_pTypeDesc->m_nFieldSize;
    for (uint16_t i = 0; i < nFields; ++i) {
        CBaseEntityOutput* pOut = static_cast<CBaseEntityOutput*>(static_cast<void*>(pCur));
        int32_t nCount = pOut->NumberOfElements();
        pSave->WriteInt(&nCount, 1);
        if (pSave->WriteFields("Value", pOut, nullptr, g_pEventValueDataDesc, g_nEventValueDataDescCount)) {
            for (EventAction_t* pAct = pOut->m_ActionList; pAct != nullptr; pAct = pAct->m_pNext) {
                if (!pSave->WriteAll(pAct, &g_EventActionDataMap)) {
                    break;
                }
            }
        }
        pCur += fieldInfo.m_pTypeDesc->m_nFieldStride;
    }
}

// 2. CEventsSaveDataOps::Parse (server:0xb34b10 / client:0xa6b400, 1ch, 22 B x2)
bool CEventsSaveDataOpsIO::Parse(const EventsSaveFieldInfo_t& fieldInfo, const char* pszValue) {
    CBaseEntityOutput* pOut = static_cast<CBaseEntityOutput*>(fieldInfo.m_pField);
    ParseEntityOutputEvent(pOut, pszValue);
    return true;
}

// 3. CAttributeDictSaveDataOps::Restore (server:0xb14990 / client:0xa69b80, 3ch, 306 B x2)
void CAttributeDictSaveDataOps::Restore(const AttrSaveFieldInfo_t& fieldInfo, IAttrRestore* pRestore) {
    int32_t nCount = pRestore->ReadInt();
    pRestore->StartBlock();
    for (int32_t i = 0; i < nCount; ++i) {
        uint32_t nKey = pRestore->ReadUint();
        uint32_t nVal;
        if ((nKey & 0xf8000000u) == 0x10000000u) {
            uint32_t hEnt = 0xffffffffu;
            pRestore->ReadEHandle("attrib", &hEnt, 1, 0);
            nVal = hEnt;
        } else {
            nVal = pRestore->ReadUint();
        }
        CAttrDictEntityOwner* pOwner = fieldInfo.m_pOwner;
        CAttributeDict* pDict = pOwner->m_pAttrDict;
        if (!pDict) {
            pDict = new CAttributeDict();
            pOwner->m_pAttrDict = pDict;
        }
        pDict->m_List.SetAttribute(nKey, nVal, nullptr);
    }
    pRestore->EndBlock();
}

// 4. CEventQueue_SaveRestoreBlockHandler::ReadRestoreHeaders (server:0xb1ad80, 1ch, 57 B)
void CEventQueue_SaveRestoreBlockHandler::ReadRestoreHeaders(IEventQueueRestore* pRestore) {
    int16_t nVersion;
    pRestore->ReadShort(&nVersion, 1, 0);
    m_bDoLoad = (nVersion == g_nEventQueueSaveVersion);
}

// 5. Schema class-binding accessors (25 B each)
CSchemaClassBinding* GetHandleEntitySchemaClassBinding() {
    EnsureSchemaSystemReady();
    return ResolveSchemaBinding(g_pHandleEntitySchemaToken);
}

CSchemaClassBinding* GetScriptComponentHelperSchemaClassBinding() {
    EnsureSchemaSystemReady();
    return ResolveSchemaBinding(g_pScriptComponentHelperSchemaToken);
}

CSchemaClassBinding* GetNewParticleEffectSchemaClassBinding() {
    EnsureSchemaSystemReady();
    return ResolveSchemaBinding(g_pNewParticleEffectSchemaToken);
}

CSchemaClassBinding* GetIParticleEffectSchemaClassBinding() {
    EnsureSchemaSystemReady();
    return ResolveSchemaBinding(g_pIParticleEffectSchemaToken);
}
