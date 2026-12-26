// src: RTTI CPoseController; str "FMod values for pose controller %s\nTYPE: %i\nTIME OFFSET: %f\nRATE: %f\nAMPLITUDE: %f\n";
//      Source SDK 2013 game/server/point_posecontroller.cpp CPoseController::InputGetFMod (same message)
// Input handler "GetFMod": prints the frequency-modulation settings of the controller.
#include "../../include/source2/server_pose_controller.h"

__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ

// src: Source SDK STRING(GetEntityName()): the entity name symbol, empty string when unset
inline const char* STRING(CUtlSymbolLarge sym) { return sym.m_pString ? sym.m_pString : ""; }
inline CUtlSymbolLarge GetEntityName(const CBaseEntity* pEntity) { return CUtlSymbolLarge(pEntity->m_pEntity->m_name); }

// server.dll:0x901690 (101 B)
void CPoseController::InputGetFMod(const PoseControllerDetail::CPoseInputData& in)
{
    DevMsg("FMod values for pose controller %s\nTYPE: %i\nTIME OFFSET: %f\nRATE: %f\nAMPLITUDE: %f\n",
           STRING(GetEntityName(this)),
           m_nFModType,
           m_fFModTimeOffset,
           m_fFModRate,
           m_fFModAmplitude);
}
