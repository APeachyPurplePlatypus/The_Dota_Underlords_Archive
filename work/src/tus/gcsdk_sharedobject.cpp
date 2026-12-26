// src: public GCSDK sharedobject.cpp (CSharedObject::RegisterFactory, Create);
//      str "Probably failed to set object type (%d) on the server/client.\n"; assert records server.dll:0xc719b0, 0xc71b00, 0xc71c48
#include "source2/econ_item.h"
#include "source2/gcsdk_util_p20.h"
#include "source2/tier1/utlsortvector.h"

namespace GCSDK {

extern CGCSpewGroup g_SharedObjectSpewGroup; // server.dll:0x1118df8, guess: name

typedef CUtlSortVector<CSharedObject::SharedObjectInfo_t, CSharedObject::CCompareSharedObject> CSharedObjectInfoVector;
extern CSharedObjectInfoVector g_vecSharedObjectInfo; // server.dll:0x1254098, guess: name

// server.dll:0xb519a0 / client.dll:0xa9acd0 (226 B)
void CSharedObject::RegisterFactory(int nTypeID, SOCreationFunc_t fnFactory, uint32_t unFlags, const char* pchClassName,
                                    const char* pchBuildCacheSubNodeName, const char* pchCreateNodeName,
                                    const char* pchUpdateNodeName) {
    SharedObjectInfo_t info;
    info.m_nTypeID = nTypeID;
    info.m_pFactoryFunction = fnFactory;
    info.m_unFlags = unFlags;
    info.m_pchClassName = pchClassName;
    info.m_pchBuildCacheSubNodeName = pchBuildCacheSubNodeName;
    info.m_pchCreateNodeName = pchCreateNodeName;
    info.m_pchUpdateNodeName = pchUpdateNodeName;
    g_vecSharedObjectInfo.InsertIfNotFound(info);
}

static const CSharedObject::SharedObjectInfo_t* FindSharedObjectInfo(int nTypeID) {
    CSharedObject::SharedObjectInfo_t infoSearch;
    infoSearch.m_nTypeID = nTypeID;
    int iInfo = g_vecSharedObjectInfo.Find(infoSearch);
    return iInfo != g_vecSharedObjectInfo.InvalidIndex() ? &g_vecSharedObjectInfo[iInfo] : nullptr;
}

// server.dll:0xb51730 / client.dll:0xa9a9e0 (159 B)
CSharedObject* CSharedObject::Create(int nTypeID) {
    const SharedObjectInfo_t* pInfo = FindSharedObjectInfo(nTypeID);
    if (!pInfo) {
        g_SharedObjectSpewGroup.EmitError("Probably failed to set object type (%d) on the server/client.\n", nTypeID);
        return nullptr;
    }
    return pInfo->m_pFactoryFunction();
}

} // namespace GCSDK

// src: CUtlVector<SharedObjectInfo_t>::InsertBefore server.dll:0xb517d0, client.dll:0xa9ab00: called by RegisterFactory.
