// src: guess - CDAC_UI_WorldDebug::OnUpdateDebugPathfindingCells updates one board cell here.
// src: str "Reserved", "HasOwner", "Reservation", "OwnerName" (client.dll:0x245450)
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_world_debug.h"
#include "source2/client_dac_npc.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_definitions.h"
#include "dac_gamemessages.pb.h"

// src: imp:vstdlib.dll
__declspec(dllimport) void V_SplitString(const char* text, const char* separator, CUtlVector<char*>& parts);

// src: guess - the OwnerName panel caches the last unit name in its name attribute.
static void UpdateOwnerName(panorama::CPanel2D* container, const CUtlString& ownerName)
{
    constexpr int ownerLabelTextType = 2;
    constexpr const char* ownerNameAttribute = "name";
    const char* currentName = container->m_pPanel->GetAttribute(ownerNameAttribute, "");
    if (ownerName.IsEqual_CaseSensitive(currentName))
        return;

    container->m_pPanel->RemoveAndDeleteChildren();
    container->m_pPanel->SetAttribute(ownerNameAttribute, ownerName.Get());
    if (ownerName.IsEmpty())
        return;

    CUtlVector<char*> parts;
    V_SplitString(ownerName.Get(), "_", parts);
    for (const char* part : parts) {
        auto* label = ::new panorama::CLabel(container, nullptr);
        label->SetText(part, ownerLabelTextType);
    }

    // V_SplitString allocates each part separately.
    for (int i = 0; i < parts.Count(); ++i)
        g_pMemAlloc->Free(parts[i]);
}

void CDAC_UI_WorldDebug::UpdateCell(panorama::CPanel2D* pCell, const CMsgCombatDebugSnapshot_PathfindingCell& cell)
{
    using panorama::CPanoramaSymbol;
    static CPanoramaSymbol reserved("Reserved");
    pCell->m_pPanel->SetHasClass(reserved, cell.reserved());
    static CPanoramaSymbol hasOwner("HasOwner");
    pCell->m_pPanel->SetHasClass(hasOwner, cell.has_owner_entindex());

    constexpr int unknownTeam = -1;
    constexpr int homeTeam = 2;
    constexpr int awayTeam = 3;
    int team = unknownTeam;
    static CUtlString ownerName;
    if (cell.has_owner_entindex()) {
        const auto ownerIndex = cell.owner_entindex();
        if (const auto* owner = g_DACClientSimulation.FindUnitByEntIndex(ownerIndex)) {
            team = static_cast<uint8_t>(owner->m_iTeamNum);
            ownerName = owner->m_pUnitDef->m_strName;
        } else {
            ownerName.Format("#%u", ownerIndex);
        }
    } else {
        ownerName = "";
    }

    static CPanoramaSymbol reservation("Reservation");
    static CPanoramaSymbol home("ReservedHome");
    static CPanoramaSymbol away("ReservedAway");
    static CPanoramaSymbol invalid("ReservedInvalid");
    switch (team) {
    case homeTeam: pCell->m_pPanel->SwitchClass(reservation, home); break;
    case awayTeam: pCell->m_pPanel->SwitchClass(reservation, away); break;
    default: pCell->m_pPanel->SwitchClass(reservation, invalid); break;
    }

    auto* child = pCell->m_pPanel->FindChildTraverseRequired("OwnerName");
    auto* container = child ? static_cast<panorama::CPanel2D*>(child->ClientPtr()) : nullptr;
    // The debug layout requires an OwnerName panel in every board cell.
    UpdateOwnerName(container, ownerName);
}
