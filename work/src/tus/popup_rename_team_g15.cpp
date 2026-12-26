// src: RTTI (.?AVCDAC_UI_Popup_RenameTeam@@; client.dll:0x1a87a0, 64 B, Track B rebind)
#include "source2/popup_rename_team_g15.h"

CDAC_UI_Popup_RenameTeam::CDAC_UI_Popup_RenameTeam(panorama::CPanel2D* pParent)
    : CUI_Popup(pParent, "RenameTeamPopup", nullptr), m_pTeamNameEntry(nullptr), m_pConfirmPanel(nullptr) {}
