// Link group: CBaseEntity::EmitSound (server.dll:0x952e70), commands of the nav mesh editor and CBreakableProp::PlayPuntSound, weapon and player functions that call it.
// The shipped EmitSound does not receive its last two arguments (they are the defaults at every call), and 0x952180 does not receive
// `this`, so these functions match only in one link. 0x952180 is a neighbour: its real body, which does not match yet, without a row.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
// src: public Source SDK 2013 game/server/nav_edit.cpp (functions of the same names), str "EDIT_BEGIN_AREA.NotCreating" ...
#include "source2/server_entity_index_lookup.h"
#include "source2/server_nav_editor.h"
#include "source2/navlib_p12.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_broadcast_recipient_filter.h"
#include "source2/server_sound_event_params.h"
#include "source2/server_emit_sound.h"
#include "source2/interfaces/ihostutils.h"
#include "source2/interfaces/idebugoverlay.h"
#include "source2/tier0/vprof.h"
#include "source2/client_command_args.h"
#include "source2/legacy/concommand.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_think_context.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/game_physics_query.h"
#include "source2/model_state_physics.h"
#include "source2/gamemovement.h"
#include "source2/server_entity_effects.h"
#include "source2/tier1/keyvalues.h"
#include "source2/server_multiplayer_player.h"

bool IsDedicatedServer(); // src: server.dll:0xbfefc0
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

extern "C" __declspec(dllimport) int V_atoi(const char* pStr); // src: imp:tier0.dll!V_atoi
extern "C" int atoi(const char* pStr); // src: server.dll:0xc121a0

extern ConVar nav_drag_selection_volume_zmax_offset; // src: server.dll:0x1291900
extern ConVar nav_drag_selection_volume_zmin_offset; // src: server.dll:0x1291990

// The tables of the shipped module that take the addresses of globals read here. python work/scripts/check_interface_regs.py
#include "source2/base_entity_schema_statics.h"
#include "include/interface_regs_server.h"
#include "source2/sound_op_game_system_factory.h"

// src: public Source SDK baseentity.h CAbsQueryScopeGuard / ABS_QUERY_GUARD
class CAbsQueryScopeGuard {
public:
    CAbsQueryScopeGuard(bool state) {
        m_bSavedState = s_bAbsQueriesValid;
        s_bAbsQueriesValid = state;
    }
    ~CAbsQueryScopeGuard() { s_bAbsQueriesValid = m_bSavedState; }

private:
    bool m_bSavedState;
};

extern ConVar snd_new_visualize; // src: server.dll:0x128ccc0

// server.dll:0x952180 (1369 B): a neighbour, it does not match yet (1356 B). The shipped code gives each of the three parameter values a
// stack slot of its own and keeps the stores of their destructors; ours shares one slot (work/notes/link-globals-alias-ab2.md).
SndOpEventGuid_t CSoundEmitterSystem::EmitSound(IRecipientFilter& filter, CEntityIndex iEntIndex, const EmitSound_t& ep) {
    SndOpEventGuid_t guid(0, -1);
    if (!ep.m_nSoundEventGuid) {
        guid = g_pSoundOpGameSystem->StartSoundEvent(filter, ep.m_pSoundName, iEntIndex.Get(), ep.m_flSoundTime);
    } else {
        guid.m_nGuid = ep.m_nSoundEventGuid;
    }

    const Vector* pOrigin = ep.m_pOrigin;
    Vector vecOrigin;
    if (!pOrigin) {
        CBaseEntity* pEntity = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, iEntIndex);
        if (pEntity) {
            vecOrigin = pEntity->m_pGameSceneNode->GetAbsOrigin();
            pOrigin = &vecOrigin;
        }
    }
    if (pOrigin) {
        g_pSoundOpGameSystem->SetSoundEventParam(filter, guid, "position", SoundEventFieldValue_t(*pOrigin));
        if (snd_new_visualize.GetInt()) {
            g_pDebugOverlay->AddTextOverlay(*pOrigin, 0.1f, "%s", ep.m_pSoundName);
        }
    }

    if (ep.m_nGender && g_pSoundOpSystem->HasSoundEventPublicField(ep.m_pSoundName, "gender")) {
        uint16_t nGender = g_pHostUtils->MapGenderToToken(ep.m_nGender);
        if (nGender != 0xffff) {
            g_pSoundOpGameSystem->SetSoundEventParam(filter, guid, "gender", SoundEventFieldValue_t(nGender));
        }
    }

    if (ep.m_flVolume != 1.0f) {
        g_pSoundOpGameSystem->SetSoundEventParam(filter, guid, "volume_atten", SoundEventFieldValue_t(ep.m_flVolume));
    }
    return guid;
}

// src: public Source SDK SoundEmitterSystem.cpp CBaseEntity::EmitSound(filter, iEntIndex, params)
inline SndOpEventGuid_t EmitSoundFromEntity(IRecipientFilter& filter, CEntityIndex iEntIndex, const EmitSound_t& params) {
    VPROF_BUDGET("CBaseEntity::EmitSound", "Sound");
    return g_SoundEmitterSystem.EmitSound(filter, iEntIndex, params);
}

// server.dll:0x952e70 (476 B). Object build: the last two arguments and `this` of 0x952180 are passed.
SndOpEventGuid_t CBaseEntity::EmitSound(const char* soundname, float soundtime, float* duration) {
    CAbsQueryScopeGuard absQueryGuard(true);
    CPASAttenuationFilter filter(this, soundname);
    EmitSound_t params;
    params.m_pSoundName = soundname;
    params.m_flSoundTime = soundtime;
    params.m_pflSoundDuration = duration;
    params.m_bWarnOnDirectWaveReference = true;

    int32_t nEntIndex;
    QueryEntIndex(&nEntIndex);
    return EmitSoundFromEntity(filter, nEntIndex, params);
}

inline CBasePlayer* PlayerByIndex(int nPlayer) {
    if (!gpGlobals || gpGlobals->m_nMaxClients < nPlayer)
        return nullptr;
    CEntityIdentity* pIdentity = IdentityByIndex(&g_pWorldEntitySystem->m_EntityList, nPlayer);
    return ToBasePlayer(pIdentity ? pIdentity->m_pInstance : nullptr);
}

inline CBasePlayer* UTIL_GetListenServerHost() {
    if (IsDedicatedServer()) {
        Warning("UTIL_GetListenServerHost() called from a dedicated server or single-player game.\n");
        return nullptr;
    }
    return PlayerByIndex(1);
}

inline void PlayEditSound(const char* pszSound) { // guess: name
    CBasePlayer* player = UTIL_GetListenServerHost();
    if (player)
        player->EmitSound(pszSound);
}

inline void CNavEditor::PrintSelectedCount() { // the end of every CommandNavSelect...Areas in the SDK. guess: name
    int nCount = m_pNavMesh->m_selectedSet.m_areas.Count();
    Msg("Selected %d areas.\n", nCount);
    if (nCount)
        PlayEditSound("EDIT_MARK.Enable");
    else
        PlayEditSound("EDIT_MARK.Disable");
}

// server.dll:0x9f7b60 (696 B)
void CNavEditor::CommandNavBeginDragSelecting() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING) && !IsEditMode(DRAG_SELECTING))
        return;

    FindActiveNavArea();

    if (IsEditMode(DRAG_SELECTING)) {
        SetEditMode(NORMAL);
        PlayEditSound("EDIT_BEGIN_AREA.NotCreating");
    } else {
        SetEditMode(DRAG_SELECTING);
        PlayEditSound("EDIT_BEGIN_AREA.NotCreating");
        m_anchor = m_editCursorPos;
        m_nDragSelectionVolumeZMax = nav_drag_selection_volume_zmax_offset.GetInt();
        m_nDragSelectionVolumeZMin = nav_drag_selection_volume_zmin_offset.GetInt();
    }
}

// server.dll:0x9f7e20 (380 B)
void CNavEditor::CommandNavEndDragSelecting() {
    if (IsEditMode(DRAG_SELECTING)) {
        // Transfer drag selected areas to the selected set
        for (CNavArea* area : m_dragSelectionSet)
            m_pNavMesh->m_selectedSet.Add(area);
    } else {
        PlayEditSound("EDIT_END_AREA.NotCreating");
    }
    SetEditMode(NORMAL);
}

// server.dll:0x9f7fa0 (703 B)
void CNavEditor::CommandNavBeginDragDeselecting() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING) && !IsEditMode(DRAG_SELECTING))
        return;

    FindActiveNavArea();

    if (IsEditMode(DRAG_SELECTING)) {
        SetEditMode(NORMAL);
        PlayEditSound("EDIT_BEGIN_AREA.NotCreating");
    } else {
        SetEditMode(DRAG_SELECTING);
        PlayEditSound("EDIT_BEGIN_AREA.NotCreating");
        m_bIsDragDeselecting = true;
        m_anchor = m_editCursorPos;
        m_nDragSelectionVolumeZMax = nav_drag_selection_volume_zmax_offset.GetInt();
        m_nDragSelectionVolumeZMin = nav_drag_selection_volume_zmin_offset.GetInt();
    }
}

// server.dll:0x9f87d0 (635 B)
void CNavEditor::CommandNavBeginShiftXY() {
    if (IsEditMode(SHIFTING_XY)) {
        SetEditMode(NORMAL);
        PlayEditSound("EDIT_END_AREA.Creating");
    } else {
        SetEditMode(SHIFTING_XY);
        PlayEditSound("EDIT_BEGIN_AREA.Creating");
        m_anchor = m_editCursorPos;
    }
}

// server.dll:0x9fdd70 (458 B)
void CNavEditor::CommandNavTogglePlaceMode() {
    if (IsEditMode(PLACE_PAINTING))
        SetEditMode(NORMAL);
    else
        SetEditMode(PLACE_PAINTING);

    PlayEditSound("EDIT_TOGGLE_PLACE_MODE");
    ClearMarked();
}

// server.dll:0x9f8a50 (431 B)
void CNavEditor::CommandNavEndShiftXY() {
    SetEditMode(NORMAL);

    Vector shiftAmount = m_editCursorPos - m_anchor;
    shiftAmount.z = 0.0f;

    // update the position of all areas in the selected set
    if (m_pNavMesh->m_selectedSet.m_areas.Count() == 0) {
        if (m_selectedArea)
            static_cast<CNavAreaLadderShift*>(m_selectedArea)->ShiftWithLadders(shiftAmount);
    } else {
        for (CNavArea* area : m_pNavMesh->m_selectedSet.m_areas)
            static_cast<CNavAreaLadderShift*>(area)->ShiftWithLadders(shiftAmount);
    }

    PlayEditSound("EDIT_END_AREA.Creating");
}

// server.dll:0x9f7810 (488 B)
void CNavEditor::CommandNavStoreSelectedSet() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    PlayEditSound("EDIT_DELETE");

    m_storedSelectedSet.RemoveAll();
    for (CNavArea* area : m_pNavMesh->m_selectedSet.m_areas)
        m_storedSelectedSet.AddToTail(area->GetID());
}

// server.dll:0x9f7a00 (346 B)
void CNavEditor::CommandNavToggleInSelectedSet() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    FindActiveNavArea();

    if (m_selectedArea) {
        if (m_pNavMesh->m_selectedSet.m_areas.Find(m_selectedArea) != m_pNavMesh->m_selectedSet.m_areas.InvalidIndex())
            m_pNavMesh->RemoveFromSelectedSet(m_selectedArea);
        else
            m_pNavMesh->m_selectedSet.Add(m_selectedArea);
        PlayEditSound("EDIT_MARK.Disable");
    }
}

// server.dll:0x9f8c00 (424 B)
void CNavEditor::CommandNavSelectBlockedAreas() {
    if (!IsEditMode(NORMAL))
        return;

    m_pNavMesh->m_selectedSet.m_areas.RemoveAll();

    for (CNavArea* area : m_pNavMesh->m_areas) {
        if (area && area->IsBlocked(TEAM_ANY))
            m_pNavMesh->m_selectedSet.Add(area);
    }

    PrintSelectedCount();
}

// server.dll:0x9f8db0 (418 B)
void CNavEditor::CommandNavSelectObstructedAreas() {
    if (!IsEditMode(NORMAL))
        return;

    m_pNavMesh->m_selectedSet.m_areas.RemoveAll();

    for (CNavArea* area : m_pNavMesh->m_areas) {
        if (area && area->HasAvoidanceObstacle(g_flNavStepHeight))
            m_pNavMesh->m_selectedSet.Add(area);
    }

    PrintSelectedCount();
}

// server.dll:0x9f8f60 (408 B)
void CNavEditor::CommandNavSelectStairs() {
    if (!IsEditMode(NORMAL))
        return;

    m_pNavMesh->m_selectedSet.m_areas.RemoveAll();

    for (CNavArea* area : m_pNavMesh->m_areas) {
        if (area && (area->GetAttributes() & NAV_MESH_STAIRS))
            m_pNavMesh->m_selectedSet.Add(area);
    }

    PrintSelectedCount();
}

// server.dll:0x9ff880 (378 B)
void CNavEditor::CommandNavCornerSelect() {
    if (!IsEditMode(NORMAL))
        return;

    FindActiveNavArea();

    if (m_selectedArea) {
        if (GetMarkedArea()) {
            m_markedCorner = static_cast<NavCornerType>((m_markedCorner + 1) % (NUM_CORNERS + 1));
            PlayEditSound("EDIT_SELECT_CORNER.MarkedArea");
        } else {
            PlayEditSound("EDIT_SELECT_CORNER.NoMarkedArea");
        }
    }
}

// server.dll:0x9f72a0 (677 B)
void CNavEditor::CommandNavDeleteAllHull(int nHull) {
    if (!m_pNavMesh->IsNavFileWritable(gpGlobals->m_pszMapName) || !IsEditMode(NORMAL))
        return;

    CUtlVector<uint32_t> areaIDs;
    for (CNavArea* area : m_pNavMesh->m_areas) {
        if (nHull == area->m_nHull)
            areaIDs.AddToTail(area->GetID());
    }

    for (uint32_t id : areaIDs) {
        CNavArea* area = m_pNavMesh->GetNavAreaByID(id);
        if (area)
            m_pNavMesh->DestroyArea(area);
    }

    PlayEditSound("EDIT_DELETE");

    m_pNavMesh->ClearAnalyzed();
    m_pNavMesh->m_selectedSet.m_areas.RemoveAll();
    ClearMarked();
}

// The console commands. src: str "nav_recall_selected_set" .. "nav_ladder_flip" (registrations 0x8aa90..0x8bca0)
static inline CNavEditor* TheNavEditor() { return static_cast<CNavEditor*>(g_pTheNavMesh->m_pNavEditor); } // guess: name

inline bool UTIL_IsCommandIssuedByServerAdmin() { // public Source SDK util.cpp
    int issuingPlayerIndex = g_nCommandClientIndex + 1;

    if (IsDedicatedServer() && issuingPlayerIndex > 0)
        return false;

    if (issuingPlayerIndex > 1)
        return false;

    return true;
}

inline void CNavEditor::CommandNavRecallSelectedSet() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    PlayEditSound("EDIT_DELETE");

    m_pNavMesh->m_selectedSet.m_areas.RemoveAll();

    for (int i = 0; i < m_storedSelectedSet.Count(); ++i) {
        CNavArea* area = m_pNavMesh->GetNavAreaByID(m_storedSelectedSet[i]);
        if (area)
            m_pNavMesh->m_selectedSet.Add(area);
    }

    Msg("Selected %d areas.\n", m_pNavMesh->m_selectedSet.m_areas.Count());
}

// server.dll:0x9e02a0 (314 B)
void CC_Nav_RecallSelectedSet(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavRecallSelectedSet();
}

inline void CNavEditor::CommandNavAddToSelectedSet() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    FindActiveNavArea();

    if (m_selectedArea) {
        m_pNavMesh->m_selectedSet.Add(m_selectedArea);
        PlayEditSound("EDIT_MARK.Enable");
    }
}

// server.dll:0x9e03e0 (236 B)
void CC_Nav_AddToSelectedSet(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavAddToSelectedSet();
}

inline void CNavEditor::CommandNavAddToSelectedSetByID(const CCommand& args) {
    if ((!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING)) || args.ArgC() < 2)
        return;

    int id = atoi(args[1]);
    CNavArea* area = m_pNavMesh->GetNavAreaByID(id);
    if (area) {
        m_pNavMesh->m_selectedSet.Add(area);
        PlayEditSound("EDIT_MARK.Enable");
        Msg("Added area %d.  ( to go there: setpos %f %f %f )\n", id, area->GetCenter().x, area->GetCenter().y, area->GetCenter().z + 5);
    } else {
        Msg("No area with id %d\n", id);
    }
}

// server.dll:0x9e04d0 (392 B)
void CC_Nav_AddToSelectedSetByID(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavAddToSelectedSetByID(args);
}

inline void CNavEditor::CommandNavRemoveFromSelectedSet() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    FindActiveNavArea();

    if (m_selectedArea) {
        m_pNavMesh->RemoveFromSelectedSet(m_selectedArea);
        PlayEditSound("EDIT_MARK.Disable");
    }
}

// server.dll:0x9e0660 (335 B)
void CC_Nav_RemoveFromSelectedSet(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavRemoveFromSelectedSet();
}

inline void CNavEditor::CommandNavClearSelectedSet() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    m_pNavMesh->m_selectedSet.m_areas.RemoveAll();
    PlayEditSound("EDIT_MARK.Disable");
}

// server.dll:0x9e07f0 (218 B)
void CC_Nav_ClearSelectedSet(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavClearSelectedSet();
}

inline void CNavEditor::CommandNavBeginSelecting() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    m_isContinuouslySelecting = true;
    m_isContinuouslyDeselecting = false;

    PlayEditSound("EDIT_BEGIN_AREA.Creating");
}

// server.dll:0x9e08d0 (211 B)
void CC_Nav_BeginSelecting(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavBeginSelecting();
}

inline void CNavEditor::CommandNavEndSelecting() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    m_isContinuouslySelecting = false;
    m_isContinuouslyDeselecting = false;

    PlayEditSound("EDIT_END_AREA.Creating");
}

// server.dll:0x9e09b0 (211 B)
void CC_Nav_EndSelecting(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavEndSelecting();
}

inline void CNavEditor::CommandNavBeginDeselecting() {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    m_isContinuouslySelecting = false;
    m_isContinuouslyDeselecting = true;

    PlayEditSound("EDIT_BEGIN_AREA.Creating");
}

// server.dll:0x9e0de0 (211 B)
void CC_Nav_BeginDeselecting(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavBeginDeselecting();
}

inline void CNavEditor::CommandNavToggleDeselecting(bool playSound) {
    if (!IsEditMode(NORMAL) && !IsEditMode(PLACE_PAINTING))
        return;

    m_isContinuouslyDeselecting = !m_isContinuouslyDeselecting;
    m_isContinuouslySelecting = false;

    if (playSound)
        PlayEditSound("EDIT_END_AREA.Creating");
}

// server.dll:0x9e0ec0 (225 B)
void CC_Nav_ToggleDeselecting(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavToggleDeselecting();
}

inline void CNavEditor::CommandNavUnmark() {
    if (!IsEditMode(NORMAL))
        return;

    PlayEditSound("EDIT_MARK.Enable");
    ClearMarked();
}

// server.dll:0x9e1260 (236 B)
void CC_Nav_Unmark(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavUnmark();
}

inline void CNavEditor::CommandNavLadderFlip() {
    if (!IsEditMode(NORMAL))
        return;

    FindActiveNavArea();

    if (m_selectedLadder) {
        CNavArea* area;

        // flip direction
        PlayEditSound("EDIT_MOVE_CORNER.MarkedArea");
        m_selectedLadder->SetDir(OppositeDirection(m_selectedLadder->GetDir()));

        // and reverse ladder's area pointers
        area = m_selectedLadder->m_pTopBehindArea;
        m_selectedLadder->m_pTopBehindArea = m_selectedLadder->m_pTopForwardArea;
        m_selectedLadder->m_pTopForwardArea = area;

        area = m_selectedLadder->m_pTopRightArea;
        m_selectedLadder->m_pTopRightArea = m_selectedLadder->m_pTopLeftArea;
        m_selectedLadder->m_pTopLeftArea = area;
    }

    ClearMarked();
}

// server.dll:0x9e1c70 (320 B)
void CC_Nav_LadderFlip(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    TheNavEditor()->CommandNavLadderFlip();
}

extern Vector vec3_origin; // src: server.dll:0x12557a0

class ShiftSet { // public Source SDK nav_edit.cpp
public:
    ShiftSet(const Vector& shift) : m_shift(shift) {}

    bool operator()(CNavArea* area) {
        static_cast<CNavAreaLadderShift*>(area)->ShiftWithLadders(m_shift);
        return true;
    }

    Vector m_shift;
};

template <typename Functor> inline bool CNavEditor::ForAllSelectedAreas(Functor& func) { // public Source SDK nav_mesh.h
    if (m_pNavMesh->m_selectedSet.m_areas.Count() == 0) {
        if (m_selectedArea) {
            if (func(m_selectedArea) == false)
                return false;
        }
    } else {
        for (CNavArea* area : m_pNavMesh->m_selectedSet.m_areas) {
            if (func(area) == false)
                return false;
        }
    }
    return true;
}

// The player is looked up at the top and tested: that is visible in the shipped code itself (0x9e243f..0x9e24ce), as in the public SDK's
// commands.
// server.dll:0x9e2410 (623 B)
void CC_Nav_Shift(const CCommandContext& context, const CCommand& args) {
    if (!UTIL_IsCommandIssuedByServerAdmin())
        return;

    CBasePlayer* player = UTIL_GetListenServerHost();
    if (player == nullptr)
        return;

    TheNavEditor()->SetEditMode(CNavEditor::NORMAL);

    Vector offset(vec3_origin);
    if (args.ArgC() > 1) {
        offset.x = V_atoi(args[1]);
        if (args.ArgC() > 2) {
            offset.y = V_atoi(args[2]);
            if (args.ArgC() > 3)
                offset.z = V_atoi(args[3]);
        }
    }

    // update the position of all areas in the selected set
    ShiftSet shift(offset);
    TheNavEditor()->ForAllSelectedAreas(shift);

    player->EmitSound("EDIT_END_AREA.Creating");
}

// The registrations. They take the addresses of the handlers; without them the link sees functions that nobody calls and gives the result
// of EmitSound the home of `args`. src: the initializers at the stated addresses, also in work/src/server.dll/dump_visible_buffs_instances.cpp
static ConCommand g_nav_recall_selected_set("nav_recall_selected_set", CC_Nav_RecallSelectedSet, "Re-selects the stored selected set.", 0x4004, nullptr); // server.dll:0x8aa90
static ConCommand g_nav_add_to_selected_set("nav_add_to_selected_set", CC_Nav_AddToSelectedSet, "Add current area to the selected set.", 0x4004, nullptr); // server.dll:0x8aae0
static ConCommand g_nav_add_to_selected_set_by_id("nav_add_to_selected_set_by_id", CC_Nav_AddToSelectedSetByID, "Add specified area id to the selected set.", 0x4004, nullptr); // server.dll:0x8ab30
static ConCommand g_nav_remove_from_selected_set("nav_remove_from_selected_set", CC_Nav_RemoveFromSelectedSet, "Remove current area from the selected set.", 0x4004, nullptr); // server.dll:0x8ab80
static ConCommand g_nav_clear_selected_set("nav_clear_selected_set", CC_Nav_ClearSelectedSet, "Clear the selected set.", 0x4004, nullptr); // server.dll:0x8ac20
static ConCommand g_nav_begin_selecting("nav_begin_selecting", CC_Nav_BeginSelecting, "Start continuously adding to the selected set.", 0x4004, nullptr); // server.dll:0x8ac70
static ConCommand g_nav_end_selecting("nav_end_selecting", CC_Nav_EndSelecting, "Stop continuously adding to the selected set.", 0x4004, nullptr); // server.dll:0x8acc0
static ConCommand g_nav_begin_deselecting("nav_begin_deselecting", CC_Nav_BeginDeselecting, "Start continuously removing from the selected set.", 0x4004, nullptr); // server.dll:0x8afe0
static ConCommand g_nav_end_deselecting("nav_end_deselecting", CC_Nav_EndSelecting, "Stop continuously removing from the selected set.", 0x4004, nullptr); // server.dll:0x8b030
static ConCommand g_nav_toggle_deselecting("nav_toggle_deselecting", CC_Nav_ToggleDeselecting, "Start or stop continuously removing from the selected set.", 0x4004, nullptr); // server.dll:0x8b080
static ConCommand g_nav_unmark("nav_unmark", CC_Nav_Unmark, "Clears the marked Area or Ladder.", 0x4004, nullptr); // server.dll:0x8b3f0
static ConCommand g_nav_ladder_flip("nav_ladder_flip", CC_Nav_LadderFlip, "Flips the selected ladder's direction.", 0x4004, nullptr); // server.dll:0x8bcb0
static ConCommand g_nav_shift("nav_shift", CC_Nav_Shift, "Shifts the selected areas by the specified amount", 0x4000, nullptr); // server.dll:0x8c070

// server.dll:0x70f700 (40 B). src: public Source SDK props.cpp CBreakableProp::PlayPuntSound
void CBreakableProp::PlayPuntSound() {
    if (!m_bUsePuntSound)
        return;
    if (m_iszPuntSound.m_pString)
        EmitSound(m_iszPuntSound.String());
}

// server.dll:0x855580 (30 B). src: public Source SDK gamemovement.cpp CGameMovement::PlaySwimSound
void CGameMovement::PlaySwimSound() {
    player->EmitSound("Player.Swim");
}

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

enum { FL_ONGROUND = 1 << 0 }; // public Source SDK const.h

// src: public Source SDK CBaseEntity::VPhysicsGetObject; as in collision_property_inlines.h, which cannot be included here
inline IPhysicsBody* VPhysicsGetObject(CBaseEntity* pEntity) {
    if (!pEntity->m_CBodyComponent)
        return nullptr;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    IPhysAggregateInstance* pAggregate = pSkeleton ? pSkeleton->m_modelState.m_pVPhysicsAggregate : nullptr;
    if (pAggregate && pAggregate->GetPartCount() > 0)
        return pAggregate->GetPart(0);
    return nullptr;
}

// server.dll:0x7c53e0 (320 B). src: public Source SDK basecombatweapon_shared.cpp CBaseCombatWeapon::FallThink
void CBaseCombatWeapon::FallThink() {
    EntitySetNextThink(this, CurTime() + 0.1f, ThinkContextHash_t());

    bool shouldMaterialize = false;
    IPhysicsBody* pPhysics = VPhysicsGetObject(this);
    if (pPhysics)
        shouldMaterialize = pPhysics->IsAsleep();
    else
        shouldMaterialize = (m_fFlags & FL_ONGROUND) ? true : false;

    if (shouldMaterialize) {
        // clatter if we have an owner (i.e., dropped by someone)
        // don't clatter if the gun is waiting to respawn (if it's waiting, it is invisible!)
        if (GetOwnerEntity())
            EmitSound("BaseCombatWeapon.WeaponDrop");
        Materialize();
    }
}

// src: public Source SDK baseanimating.cpp CBaseAnimating::DoMuzzleFlash; expanded here, so without its virtual slot
enum { EF_MUZZLEFLASH_BITS = 2 }; // public Source SDK const.h
inline void AdvanceMuzzleFlashParity(CBaseAnimating* pAnimating) {
    pAnimating->m_nMuzzleFlashParity = static_cast<uint8_t>((pAnimating->m_nMuzzleFlashParity + 1) & ((1 << EF_MUZZLEFLASH_BITS) - 1));
}

// server.dll:0x7c5520 (241 B). src: public Source SDK basecombatweapon.cpp CBaseCombatWeapon::Materialize
void CBaseCombatWeapon::Materialize() {
    if (IsEffectActive(EF_NODRAW)) {
        EmitSound("BaseCombatWeapon.WeaponMaterialize");
        RemoveEffects(this, EF_NODRAW);
        AdvanceMuzzleFlashParity(this);
    }
    CollisionProp_SetSolid(&m_Collision, SOLID_BBOX);
    CollisionProp_MarkSurroundingBoundsDirty(&m_Collision);
    SetPickupTouch();
    EntitySetThink(this, static_cast<BASEPTR>(nullptr), 0.0f, ThinkContextHash_t(), nullptr);
}

// server.dll:0x8dfab0 (42 B). src: public Source SDK player.cpp CBasePlayer::DeathSound
void CBasePlayer::DeathSound(const CTakeDamageInfo& info) {
    // Did we die from falling?
    if (m_bitsDamageType & DMG_FALL)
        EmitSound("Player.FallGib");
    else
        EmitSound("Player.Death");
}

// server.dll:0x7baba0 (85 B). src: public Source SDK basecombatcharacter.cpp CBaseCombatCharacter::CorpseGib; gibs are not spawned in this build
bool CBaseCombatCharacter::CorpseGib(const CTakeDamageInfo& info) {
    CGameTrace tr;
    EmitSound("BaseCombatCharacter.CorpseGib");
    return false;
}

enum { MP_CONCEPT_NONE = -1 };

// server.dll:0x7e9b70 (202 B). src: public Source SDK multiplay basemultiplayerplayer.cpp
CBaseMultiplayerPlayer::CBaseMultiplayerPlayer() {
    m_iCurrentConcept = MP_CONCEPT_NONE;
    m_flLastForcedChangeTeamTime = -1;
    m_iBalanceScore = 0;
    m_flConnectionTime = CurTime();
    m_pExpresser = nullptr;

    // per life achievement counters
    m_pAchievementKV = new KeyValues("achievement_counts");

    m_flAreaCaptureScoreAccumulator = 0.0f;
}

// server.dll:0x7e9c40 (135 B) with the scalar deleting destructor
CBaseMultiplayerPlayer::~CBaseMultiplayerPlayer() {
    m_pAchievementKV->deleteThis();
    delete m_pExpresser;
}

// server.dll:0x952b90 (22 B), vtable 0xefe470 slot 195.
// Forwards to CBaseEntity::EmitSound (server.dll:0x952e70) with default flSoundTime/pDuration;
// /GL LTCG dead-arg elimination strips them, leaving the 22-byte thunk.
void CBaseEntity::ScriptEmitSound(const char* pszSoundName)
{
    EmitSound(pszSoundName);
}
