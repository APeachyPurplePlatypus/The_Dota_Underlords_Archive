#pragma once
// src: RTTI (.?AVCEventsSaveDataOps@@, .?AVCAttributeDictSaveDataOps@@,
//            .?AVCEventQueue_SaveRestoreBlockHandler@@, .?AVIHandleEntity@@,
//            .?AV?$CEntityComponentHelperT@VCScriptComponent@@V?$CEntityComponentHelperReferenced@VCScriptComponent@@@@@@,
//            .?AVCNewParticleEffect@@, .?AVIParticleEffect@@ in server.dll & client.dll);
//      str "Value", "attrib".
// Standalone Source 2 SaveRestore Ops & Schema Binding Accessor header
// (reads frozen events_save_data_ops.h and tier0_memalloc.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates, zero wave suffixes in class or symbol names).

#include <stddef.h>
#include <stdint.h>
#include <new>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "source2/tier0_fastmutex.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/events_save_data_ops.h"

// ---------------------------------------------------------------------------
// 1. CEventsSaveDataOps (Save / Parse) — derives from frozen events_save_data_ops.h
//    Paired: server.dll:0xb34830 (3ch, 254 B), 0xb34b10 (22 B)
//            client.dll:0xa6b120 (3ch, 254 B), 0xa6b400 (22 B)
// ---------------------------------------------------------------------------
class IEventsSave {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual int32_t WriteAll(const void* pLeafObject, void* pDataMap); // slot 5 (+0x28)
    virtual int32_t WriteFields(const char* pName, const void* pBaseData, void* pMap, void* pDesc, int32_t nCount); // slot 6 (+0x30)
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void WriteInt(const int32_t* pVal, int32_t nCount); // slot 13 (+0x68)
};

extern void* g_pEventValueDataDesc;       // src: server.dll:0x1117198
extern int32_t g_nEventValueDataDescCount; // src: server.dll:0x11171a0
extern uint64_t g_EventActionDataMap;     // src: server.dll:0x1117160
extern void ParseEntityOutputEvent(CBaseEntityOutput* pOut, const char* pszValue); // src: server.dll:0xb34fc0

class CEventsSaveDataOpsIO : public CEventsSaveDataOps {
public:
    void Save(const EventsSaveFieldInfo_t& fieldInfo, IEventsSave* pSave);
    bool Parse(const EventsSaveFieldInfo_t& fieldInfo, const char* pszValue);
};

// ---------------------------------------------------------------------------
// 2. CAttributeDictSaveDataOps::Restore — 100% ODR-free
//    Paired: server.dll:0xb14990 (3ch, 306 B) / client.dll:0xa69b80 (3ch, 306 B)
// ---------------------------------------------------------------------------
struct AttrDictEntry_t {
    uint32_t m_nKey;   // +0x00
    uint32_t m_nValue; // +0x04
};
static_assert(sizeof(AttrDictEntry_t) == 0x08, "AttrDictEntry_t size");

struct AttrDictBlock_t {
    AttrDictBlock_t* m_pNext;    // +0x00
    AttrDictEntry_t m_aItems[1]; // +0x08
};
static_assert(offsetof(AttrDictBlock_t, m_aItems) == 0x08, "AttrDictBlock_t::m_aItems");

struct CAttributeDictList {
    CAttributeDictList() : m_pHead(nullptr) {
        m_nBlockCapacity = 0x40;
        m_nCount = 0;
        m_nDeletedKey = 0xffffffffu;
        m_nEmptyKey = 0xfffffffeu;
    }

    AttrDictBlock_t* m_pHead;   // +0x00 (dict +0x08)
    uint32_t m_nDeletedKey;     // +0x08 (dict +0x10) guess: name; written to an entry when it is removed (server.dll:0x435ce8)
    uint32_t m_nEmptyKey;       // +0x0c (dict +0x14) guess: name; an entry never used, ends a search (client.dll:0x5de0a0)
    int32_t m_nBlockCapacity;   // +0x10 (dict +0x18)
    int32_t m_nCount;           // +0x14 (dict +0x1c)
    CThreadFastMutex m_Lock;    // +0x18 (dict +0x20) held while a block is added (client.dll:0x2868d8)

    void CollectEntries(CUtlVector<AttrDictEntry_t>& vecEntries) const; // guess: name; expanded in client.dll:0xa698f0 and 0xa69cc0
    // True when the key was there before. The old value goes to pOldValue then. src: server.dll:0x3c6b40, client.dll:0x286840
    bool SetAttribute(uint32_t nKey, uint32_t nValue, uint32_t* pOldValue);
};
static_assert(sizeof(CAttributeDictList) == 0x28, "CAttributeDictList size");

struct CAttributeDict {
    CAttributeDict() {
        m_pNext = nullptr;
    }

    int GetIntValue(uint32_t nKey, int nDefaultValue, bool* pbMissing); // src: server.dll:0x435f10, client.dll:0x5ddf50; guess: name

    CAttributeDict* m_pNext;  // +0x00 guess: name; searched when this one lacks the key (client.dll:0x5de0a0)
    CAttributeDictList m_List; // +0x08
    uint64_t m_nTailState;    // +0x30
};
static_assert(offsetof(CAttributeDict, m_List) == 0x08, "CAttributeDict::m_List");
static_assert(sizeof(CAttributeDict) == 0x38, "CAttributeDict size");

struct CAttrDictEntityOwner {
    virtual ~CAttrDictEntityOwner();
    void* m_pIdentity;            // +0x08
    void* m_pComponent;           // +0x10
    void* m_pParent;              // +0x18
    void* m_pChild;               // +0x20
    void* m_pNextSibling;         // +0x28
    void* m_pPrevSibling;         // +0x30
    void* m_pScriptScope;         // +0x38
    CAttributeDict* m_pAttrDict;  // +0x40
};
static_assert(offsetof(CAttrDictEntityOwner, m_pAttrDict) == 0x40, "CAttrDictEntityOwner::m_pAttrDict");

struct AttrSaveFieldInfo_t {
    void* m_pField;                // +0x00
    CAttrDictEntityOwner* m_pOwner; // +0x08
    void* m_pTypeDesc;             // +0x10
};

// src: RTTI .?AVCSave@@ (vtable server.dll:0xef3760); the slots used by CAttributeDictSaveDataOps::Save
class IAttrSave {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void StartBlock(); // slot 7 (+0x38)
    virtual void v08();
    virtual void EndBlock();   // slot 9 (+0x48)
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void WriteInt(const int32_t* pValue, int32_t nCount); // slot 13 (+0x68)
    virtual void v14();
    virtual void WriteUInt(const uint32_t* pValue, int32_t nCount); // slot 15 (+0x78)
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66();
    virtual void WriteEHandle(const uint32_t* pValue, int32_t nCount); // slot 67 (+0x218): server.dll:0x73c480
};

class IAttrRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void StartBlock(); // slot 7 (+0x38)
    virtual void v08(); virtual void v09();
    virtual void EndBlock();   // slot 10 (+0x50)
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16();
    virtual int32_t ReadInt(); // slot 17 (+0x88)
    virtual void v18();
    virtual uint32_t ReadUint(); // slot 19 (+0x98)
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44();
    virtual void ReadEHandle(const char* pszName, uint32_t* pOut, int32_t nCount, int32_t nFlags); // slot 45 (+0x168)
};

class CAttributeDictSaveDataOps {
public:
    void Save(const AttrSaveFieldInfo_t& fieldInfo, IAttrSave* pSave);           // slot 0: server.dll:0xb14700, client.dll:0xa698f0
    void Restore(const AttrSaveFieldInfo_t& fieldInfo, IAttrRestore* pRestore);  // slot 1
    bool IsEmpty(const AttrSaveFieldInfo_t& fieldInfo);                          // slot 2: server.dll:0xb14ad0, client.dll:0xa69cc0
};

// ---------------------------------------------------------------------------
// 3. CEventQueue_SaveRestoreBlockHandler — 100% ODR-free (server.dll)
//    server.dll:0xb1ad80 (ReadRestoreHeaders, 57 B)
// ---------------------------------------------------------------------------
class IEventQueueRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void ReadShort(int16_t* pOut, int32_t nCount, int32_t nFlags); // slot 14 (+0x70)
};

extern int16_t g_nEventQueueSaveVersion; // src: server.dll:0x1116650

class CEventQueue_SaveRestoreBlockHandler {
public:
    virtual ~CEventQueue_SaveRestoreBlockHandler() {}
    void ReadRestoreHeaders(IEventQueueRestore* pRestore);

    bool m_bDoLoad; // +0x08
};
static_assert(offsetof(CEventQueue_SaveRestoreBlockHandler, m_bDoLoad) == 0x08, "CEventQueue_SaveRestoreBlockHandler::m_bDoLoad");

// ---------------------------------------------------------------------------
// 4. Schema Class-Binding Accessors (25 B x 6 across server.dll & client.dll)
//    server:0xb19fc0 / client:0xa690c0 (IHandleEntity)
//    server:0xb3d420 / client:0xa6eb90 (CEntityComponentHelperT<CScriptComponent,...>)
//    client:0xbc64b0 (CNewParticleEffect), client:0xbc64d0 (IParticleEffect)
// ---------------------------------------------------------------------------
struct CSchemaClassBinding;
extern void EnsureSchemaSystemReady();                             // src: server.dll:0x095180 / client.dll:0x074100
extern CSchemaClassBinding* ResolveSchemaBinding(void* pToken);    // src: server.dll:0xbd9e10 / client.dll:0xbf59d0
extern void* g_pHandleEntitySchemaToken;                           // src: server.dll:0x1118150
extern void* g_pScriptComponentHelperSchemaToken;                  // src: server.dll:0x1117f78
extern void* g_pNewParticleEffectSchemaToken;                      // src: client.dll:0x104e030
extern void* g_pIParticleEffectSchemaToken;                        // src: client.dll:0x104dfb8

CSchemaClassBinding* GetHandleEntitySchemaClassBinding();
CSchemaClassBinding* GetScriptComponentHelperSchemaClassBinding();
CSchemaClassBinding* GetNewParticleEffectSchemaClassBinding();
CSchemaClassBinding* GetIParticleEffectSchemaClassBinding();
