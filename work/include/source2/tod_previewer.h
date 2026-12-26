#pragma once
// src: RTTI (.?AVCEnvTimeOfDayPreviewer@@, .?AVIToolObject@@, .?AVCTimeOfDayDynamicKeys@@,
//      .?AVCTimeOfDayDynamicValues@@, .?AV?$TypeInfoT@VIToolObject@@@Detail@Reflection@@);
//      server.dll:0x3b0b60 / client.dll:0x074490 (GetTypeInfo, 222 B),
//      server.dll:0x3be220 / client.dll:0x27d830 (scalar deleting dtor, 228 B).
// Reads frozen client_lightprobe.h (IToolObject) and tier1/utlvector.h (CUtlVector) read-only.

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "client_lightprobe.h"
#include "tier1/utlvector.h"
#include "time_of_day_dynamic.h"

extern unsigned int ReflectionHashFuncSig(const char* pszSig);

namespace Reflection {
namespace Detail {

class TypeInfoBase {
public:
    TypeInfoBase(const char* pszName, unsigned int nTypeID);
    virtual ~TypeInfoBase();
    uint8_t m_TypeInfoState[0x28]; // RULE-EXCEPTION: filler-member, opaque Reflection::Detail::TypeInfoBase fields (+0x08..+0x30)
};
static_assert(sizeof(TypeInfoBase) == 0x30, "Reflection::Detail::TypeInfoBase size");

template <typename T>
class TypeInfoT : public TypeInfoBase {
public:
    TypeInfoT(const char* pszName, unsigned int nTypeID) : TypeInfoBase(pszName, nTypeID) {}
    virtual ~TypeInfoT() override {}
};

} // namespace Detail
} // namespace Reflection

struct IToolObjMgr {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Unregister(void* pHandle); // slot 12 (+0x60)
};

extern IToolObjMgr* g_pToolObjMgr;
extern void* g_pTodPreviewerHandle;

struct CTimeOfDayStaticBlock {
    ~CTimeOfDayStaticBlock();
    uint8_t m_StaticBlockData[0x4b0]; // RULE-EXCEPTION: filler-member, opaque time-of-day static block (+0x00..+0x4b0)
};
static_assert(sizeof(CTimeOfDayStaticBlock) == 0x4b0, "CTimeOfDayStaticBlock size");

class CEnvTimeOfDayPreviewer : public IToolObject {
public:
    static CUtlVector<CEnvTimeOfDayPreviewer*> s_Previewers;
    static Reflection::Detail::TypeInfoT<IToolObject>* GetTypeInfo();

    uint8_t m_PreviewerFlags[0x08];    // +0x008..+0x010 // RULE-EXCEPTION: filler-member, opaque previewer header fields
    CTimeOfDayStaticBlock m_Static;    // +0x010..+0x4c0
    CTimeOfDayDynamicKeys m_DynKeys;   // +0x4c0..+0x548
    CTimeOfDayDynamicValues m_DynVals; // +0x548..+0x660

    CEnvTimeOfDayPreviewer();
    virtual ~CEnvTimeOfDayPreviewer() override;
};
static_assert(offsetof(CEnvTimeOfDayPreviewer, m_Static) == 0x010, "CEnvTimeOfDayPreviewer::m_Static");
static_assert(offsetof(CEnvTimeOfDayPreviewer, m_DynKeys) == 0x4c0, "CEnvTimeOfDayPreviewer::m_DynKeys");
static_assert(offsetof(CEnvTimeOfDayPreviewer, m_DynVals) == 0x548, "CEnvTimeOfDayPreviewer::m_DynVals");
static_assert(sizeof(CEnvTimeOfDayPreviewer) == 0x660, "CEnvTimeOfDayPreviewer size");
