// CBaseFlex: a flex controller number of a scene file to the number of the model.
// src: public Source SDK baseflex_shared.cpp / c_baseflex.cpp, CBaseFlex::FlexControllerLocalToGlobal; the message and file name are strings of server.dll:0x3aee90
#include "source2/server_entities.h"
#include "source2/flex_local_to_global.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

static inline int ENTINDEX(const CBaseEntity* pEnt)
{
    CEntityIndex nIndex = pEnt->GetEntityIndex();
    return nIndex.Get();
}

// server.dll:0x3aee90 (468 B)
int CBaseFlex::FlexControllerLocalToGlobal(const flexsettinghdr_t* pSettinghdr, int key)
{
    int idx = m_LocalToGlobal.FindKey(pSettinghdr);
    if (idx == m_LocalToGlobal.InvalidIndex()) {
        // This should never happen!!!
        Warning("Unable to find mapping for flexcontroller %i, settings %p on %i/%s\n", key, pSettinghdr, ENTINDEX(this), m_pEntity->GetClassname());
        EnsureTranslations(pSettinghdr);
        idx = m_LocalToGlobal.FindKey(pSettinghdr);
        if (idx == m_LocalToGlobal.InvalidIndex())
            UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\baseflex_shared.cpp", 170, "CBaseFlex::FlexControllerLocalToGlobal", "CBaseFlex::FlexControllerLocalToGlobal failed!\n");
    }

    FS_LocalToGlobal_t& result = m_LocalToGlobal[idx];
    return result.m_Mapping[key];
}
