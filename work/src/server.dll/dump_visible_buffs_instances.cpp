// Per-instance registration objects of module server.dll (concmd): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

void FUN_002c0040(const CCommandContext& context, const CCommand& command);
void FUN_002c0210(const CCommandContext& context, const CCommand& command);
void FUN_002c0dd0(const CCommandContext& context, const CCommand& command);
void FUN_002d32b0(const CCommandContext& context, const CCommand& command);
void FUN_002d3450(const CCommandContext& context, const CCommand& command);
void FUN_002d35a0(const CCommandContext& context, const CCommand& command);
void FUN_007e0f70(const CCommandContext& context, const CCommand& command);
void FUN_009dfa00(const CCommandContext& context, const CCommand& command);
void FUN_009dfa50(const CCommandContext& context, const CCommand& command);
void FUN_009dfaa0(const CCommandContext& context, const CCommand& command);
void FUN_009dff10(const CCommandContext& context, const CCommand& command);
void FUN_009e0220(const CCommandContext& context, const CCommand& command);
void FUN_009e0260(const CCommandContext& context, const CCommand& command);
void FUN_009e02a0(const CCommandContext& context, const CCommand& command);
void FUN_009e03e0(const CCommandContext& context, const CCommand& command);
void FUN_009e04d0(const CCommandContext& context, const CCommand& command);
void FUN_009e0660(const CCommandContext& context, const CCommand& command);
void FUN_009e07b0(const CCommandContext& context, const CCommand& command);
void FUN_009e07f0(const CCommandContext& context, const CCommand& command);
void FUN_009e08d0(const CCommandContext& context, const CCommand& command);
void FUN_009e09b0(const CCommandContext& context, const CCommand& command);
void FUN_009e0a90(const CCommandContext& context, const CCommand& command);
void FUN_009e0ad0(const CCommandContext& context, const CCommand& command);
void FUN_009e0b10(const CCommandContext& context, const CCommand& command);
void FUN_009e0b50(const CCommandContext& context, const CCommand& command);
void FUN_009e0b90(const CCommandContext& context, const CCommand& command);
void FUN_009e0be0(const CCommandContext& context, const CCommand& command);
void FUN_009e0c40(const CCommandContext& context, const CCommand& command);
void FUN_009e0ca0(const CCommandContext& context, const CCommand& command);
void FUN_009e0cf0(const CCommandContext& context, const CCommand& command);
void FUN_009e0de0(const CCommandContext& context, const CCommand& command);
void FUN_009e0ec0(const CCommandContext& context, const CCommand& command);
void FUN_009e0fb0(const CCommandContext& context, const CCommand& command);
void FUN_009e1000(const CCommandContext& context, const CCommand& command);
void FUN_009e1040(const CCommandContext& context, const CCommand& command);
void FUN_009e1150(const CCommandContext& context, const CCommand& command);
void FUN_009e1190(const CCommandContext& context, const CCommand& command);
void FUN_009e11d0(const CCommandContext& context, const CCommand& command);
void FUN_009e1210(const CCommandContext& context, const CCommand& command);
void FUN_009e1260(const CCommandContext& context, const CCommand& command);
void FUN_009e1350(const CCommandContext& context, const CCommand& command);
void FUN_009e1390(const CCommandContext& context, const CCommand& command);
void FUN_009e13d0(const CCommandContext& context, const CCommand& command);
void FUN_009e1410(const CCommandContext& context, const CCommand& command);
void FUN_009e1450(const CCommandContext& context, const CCommand& command);
void FUN_009e1490(const CCommandContext& context, const CCommand& command);
void FUN_009e14d0(const CCommandContext& context, const CCommand& command);
void FUN_009e1510(const CCommandContext& context, const CCommand& command);
void FUN_009e1550(const CCommandContext& context, const CCommand& command);
void FUN_009e1590(const CCommandContext& context, const CCommand& command);
void FUN_009e15d0(const CCommandContext& context, const CCommand& command);
void FUN_009e1610(const CCommandContext& context, const CCommand& command);
void FUN_009e1650(const CCommandContext& context, const CCommand& command);
void FUN_009e16f0(const CCommandContext& context, const CCommand& command);
void FUN_009e18d0(const CCommandContext& context, const CCommand& command);
void FUN_009e18e0(const CCommandContext& context, const CCommand& command);
void FUN_009e18f0(const CCommandContext& context, const CCommand& command);
void FUN_009e19f0(const CCommandContext& context, const CCommand& command);
void FUN_009e1a30(const CCommandContext& context, const CCommand& command);
void FUN_009e1aa0(const CCommandContext& context, const CCommand& command);
void FUN_009e1af0(const CCommandContext& context, const CCommand& command);
void FUN_009e1b00(const CCommandContext& context, const CCommand& command);
void FUN_009e1b40(const CCommandContext& context, const CCommand& command);
void FUN_009e1b90(const CCommandContext& context, const CCommand& command);
void FUN_009e1be0(const CCommandContext& context, const CCommand& command);
void FUN_009e1c30(const CCommandContext& context, const CCommand& command);
void FUN_009e1c70(const CCommandContext& context, const CCommand& command);
void FUN_009e1db0(const CCommandContext& context, const CCommand& command);
void FUN_009e1e00(const CCommandContext& context, const CCommand& command);
void FUN_009e1e60(const CCommandContext& context, const CCommand& command);
void FUN_009e1ec0(const CCommandContext& context, const CCommand& command);
void FUN_009e1ff0(const CCommandContext& context, const CCommand& command);
void FUN_009e2050(const CCommandContext& context, const CCommand& command);
void FUN_009e29f0(const CCommandContext& context, const CCommand& command);
void FUN_00a18030(const CCommandContext& context, const CCommand& command);
void FUN_00a188d0(const CCommandContext& context, const CCommand& command);

// src: str "dac_create_test_npc" (dyninit rva 0x374b0)
static ConCommand g_dac_create_test_npc("dac_create_test_npc", FUN_002c0040, "DAC: Create a test NPC", 0x4004, nullptr);
// src: str "dac_create_test_combat" (dyninit rva 0x37500)
static ConCommand g_dac_create_test_combat("dac_create_test_combat", FUN_002c0210, "DAC: Create a combat", 0x4004, nullptr);
// src: str "dac_destroy_npcs" (dyninit rva 0x37550)
static ConCommand g_dac_destroy_npcs("dac_destroy_npcs", FUN_002c0dd0, "DAC: Destroy all npcs", 0x4004, nullptr);
// src: str "dac_pathfind_find_path_to_cell" (dyninit rva 0x387f0)
static ConCommand g_dac_pathfind_find_path_to_cell("dac_pathfind_find_path_to_cell", FUN_002d32b0, "DAC: Finds a path between two points on the grid", 0x4004, nullptr);
// src: str "dac_pathfind_find_path_to_vector" (dyninit rva 0x38840)
static ConCommand g_dac_pathfind_find_path_to_vector("dac_pathfind_find_path_to_vector", FUN_002d3450, "DAC: Finds a path between two vectors", 0x4004, nullptr);
// src: str "dac_draw_range_radius" (dyninit rva 0x38890)
static ConCommand g_dac_draw_range_radius("dac_draw_range_radius", FUN_002d35a0, "DAC: Finds a path between two vectors", 0x4004, nullptr);
// src: str "ent_create" (dyninit rva 0x66dd0)
static ConCommand g_ent_create("ent_create", FUN_007e0f70, "Creates an entity of the given type where the player is looking.", 0x4004, nullptr);
// src: str "nav_delete" (dyninit rva 0x8a860)
static ConCommand g_nav_delete("nav_delete", FUN_009dfa00, "Deletes the currently highlighted Area.", 0x4004, nullptr);
// src: str "nav_delete_marked" (dyninit rva 0x8a8b0)
static ConCommand g_nav_delete_marked("nav_delete_marked", FUN_009dfa50, "Deletes the currently marked Area (if any).", 0x4004, nullptr);
// src: str "nav_delete_all_hull" (dyninit rva 0x8a900)
static ConCommand g_nav_delete_all_hull("nav_delete_all_hull", FUN_009dfaa0, "Deletes all areas with given hull category.", 0x4004, nullptr);
// src: str "nav_flood_select" (dyninit rva 0x8a9a0)
static ConCommand g_nav_flood_select("nav_flood_select", FUN_009dff10, "Selects the current Area and all Areas connected to it, recursively. To clear a selection, use this command again.", 0x4004, nullptr);
// src: str "nav_toggle_selected_set" (dyninit rva 0x8a9f0)
static ConCommand g_nav_toggle_selected_set("nav_toggle_selected_set", FUN_009e0220, "Toggles all areas into/out of the selected set.", 0x4004, nullptr);
// src: str "nav_store_selected_set" (dyninit rva 0x8aa40)
static ConCommand g_nav_store_selected_set("nav_store_selected_set", FUN_009e0260, "Stores the current selected set for later retrieval.", 0x4004, nullptr);
// src: str "nav_recall_selected_set" (dyninit rva 0x8aa90)
static ConCommand g_nav_recall_selected_set("nav_recall_selected_set", FUN_009e02a0, "Re-selects the stored selected set.", 0x4004, nullptr);
// src: str "nav_add_to_selected_set" (dyninit rva 0x8aae0)
static ConCommand g_nav_add_to_selected_set("nav_add_to_selected_set", FUN_009e03e0, "Add current area to the selected set.", 0x4004, nullptr);
// src: str "nav_add_to_selected_set_by_id" (dyninit rva 0x8ab30)
static ConCommand g_nav_add_to_selected_set_by_id("nav_add_to_selected_set_by_id", FUN_009e04d0, "Add specified area id to the selected set.", 0x4004, nullptr);
// src: str "nav_remove_from_selected_set" (dyninit rva 0x8ab80)
static ConCommand g_nav_remove_from_selected_set("nav_remove_from_selected_set", FUN_009e0660, "Remove current area from the selected set.", 0x4004, nullptr);
// src: str "nav_toggle_in_selected_set" (dyninit rva 0x8abd0)
static ConCommand g_nav_toggle_in_selected_set("nav_toggle_in_selected_set", FUN_009e07b0, "Remove current area from the selected set.", 0x4004, nullptr);
// src: str "nav_clear_selected_set" (dyninit rva 0x8ac20)
static ConCommand g_nav_clear_selected_set("nav_clear_selected_set", FUN_009e07f0, "Clear the selected set.", 0x4004, nullptr);
// src: str "nav_begin_selecting" (dyninit rva 0x8ac70)
static ConCommand g_nav_begin_selecting("nav_begin_selecting", FUN_009e08d0, "Start continuously adding to the selected set.", 0x4004, nullptr);
// src: str "nav_end_selecting" (dyninit rva 0x8acc0)
static ConCommand g_nav_end_selecting("nav_end_selecting", FUN_009e09b0, "Stop continuously adding to the selected set.", 0x4004, nullptr);
// src: str "nav_begin_drag_selecting" (dyninit rva 0x8ad10)
static ConCommand g_nav_begin_drag_selecting("nav_begin_drag_selecting", FUN_009e0a90, "Start dragging a selection area.", 0x4004, nullptr);
// src: str "nav_end_drag_selecting" (dyninit rva 0x8ad60)
static ConCommand g_nav_end_drag_selecting("nav_end_drag_selecting", FUN_009e0ad0, "Stop dragging a selection area.", 0x4004, nullptr);
// src: str "nav_begin_drag_deselecting" (dyninit rva 0x8adb0)
static ConCommand g_nav_begin_drag_deselecting("nav_begin_drag_deselecting", FUN_009e0b10, "Start dragging a selection area.", 0x4004, nullptr);
// src: str "nav_end_drag_deselecting" (dyninit rva 0x8ae00)
static ConCommand g_nav_end_drag_deselecting("nav_end_drag_deselecting", FUN_009e0b50, "Stop dragging a selection area.", 0x4004, nullptr);
// src: str "nav_raise_drag_volume_max" (dyninit rva 0x8ae50)
static ConCommand g_nav_raise_drag_volume_max("nav_raise_drag_volume_max", FUN_009e0b90, "Raise the top of the drag select volume.", 0x4004, nullptr);
// src: str "nav_lower_drag_volume_max" (dyninit rva 0x8aea0)
static ConCommand g_nav_lower_drag_volume_max("nav_lower_drag_volume_max", FUN_009e0be0, "Lower the top of the drag select volume.", 0x4004, nullptr);
// src: str "nav_raise_drag_volume_min" (dyninit rva 0x8aef0)
static ConCommand g_nav_raise_drag_volume_min("nav_raise_drag_volume_min", FUN_009e0c40, "Raise the bottom of the drag select volume.", 0x4004, nullptr);
// src: str "nav_lower_drag_volume_min" (dyninit rva 0x8af40)
static ConCommand g_nav_lower_drag_volume_min("nav_lower_drag_volume_min", FUN_009e0ca0, "Lower the bottom of the drag select volume.", 0x4004, nullptr);
// src: str "nav_toggle_selecting" (dyninit rva 0x8af90)
static ConCommand g_nav_toggle_selecting("nav_toggle_selecting", FUN_009e0cf0, "Start or stop continuously adding to the selected set.", 0x4004, nullptr);
// src: str "nav_begin_deselecting" (dyninit rva 0x8afe0)
static ConCommand g_nav_begin_deselecting("nav_begin_deselecting", FUN_009e0de0, "Start continuously removing from the selected set.", 0x4004, nullptr);
// src: str "nav_end_deselecting" (dyninit rva 0x8b030)
static ConCommand g_nav_end_deselecting("nav_end_deselecting", FUN_009e09b0, "Stop continuously removing from the selected set.", 0x4004, nullptr);
// src: str "nav_toggle_deselecting" (dyninit rva 0x8b080)
static ConCommand g_nav_toggle_deselecting("nav_toggle_deselecting", FUN_009e0ec0, "Start or stop continuously removing from the selected set.", 0x4004, nullptr);
// src: str "nav_select_half_space" (dyninit rva 0x8b0d0)
static ConCommand g_nav_select_half_space("nav_select_half_space", FUN_009e0fb0, "Selects any areas that intersect the given half-space.", 0x4004, nullptr);
// src: str "nav_begin_shift_xy" (dyninit rva 0x8b120)
static ConCommand g_nav_begin_shift_xy("nav_begin_shift_xy", FUN_009e1000, "Begin shifting the Selected Set.", 0x4004, nullptr);
// src: str "nav_end_shift_xy" (dyninit rva 0x8b170)
static ConCommand g_nav_end_shift_xy("nav_end_shift_xy", FUN_009e1040, "Finish shifting the Selected Set.", 0x4004, nullptr);
// src: str "nav_split" (dyninit rva 0x8b2b0)
static ConCommand g_nav_split("nav_split", FUN_009e1150, "To split an Area into two, align the split line using your cursor and invoke the split command.", 0x4004, nullptr);
// src: str "nav_split_aa" (dyninit rva 0x8b300)
static ConCommand g_nav_split_aa("nav_split_aa", FUN_009e1190, "To split an area into two, align the split line using your cursor and invoke the split command.", 0x4004, nullptr);
// src: str "nav_merge" (dyninit rva 0x8b350)
static ConCommand g_nav_merge("nav_merge", FUN_009e11d0, "To merge two Areas into one, mark the first Area, highlight the second by pointing your cursor at it, and invoke the merge command.", 0x4004, nullptr);
// src: str "nav_mark" (dyninit rva 0x8b3a0)
static ConCommand g_nav_mark("nav_mark", FUN_009e1210, "Marks the Area or Ladder under the cursor for manipulation by subsequent editing commands.", 0x4004, nullptr);
// src: str "nav_unmark" (dyninit rva 0x8b3f0)
static ConCommand g_nav_unmark("nav_unmark", FUN_009e1260, "Clears the marked Area or Ladder.", 0x4004, nullptr);
// src: str "nav_begin_area" (dyninit rva 0x8b440)
static ConCommand g_nav_begin_area("nav_begin_area", FUN_009e1350, "Defines a corner of a new Area or Ladder. To complete the Area or Ladder, drag the opposite corner to the desired location and issue a 'nav_end_area' command.", 0x4004, nullptr);
// src: str "nav_end_area" (dyninit rva 0x8b490)
static ConCommand g_nav_end_area("nav_end_area", FUN_009e1390, "Defines the second corner of a new Area or Ladder and creates it.", 0x4004, nullptr);
// src: str "nav_auto_build_area" (dyninit rva 0x8b4e0)
static ConCommand g_nav_auto_build_area("nav_auto_build_area", FUN_009e13d0, "Build out high-precision areas around the edit cursor and create them.", 0x4004, nullptr);
// src: str "nav_connect" (dyninit rva 0x8b530)
static ConCommand g_nav_connect("nav_connect", FUN_009e1410, "To connect two Areas, mark the first Area, highlight the second Area, then invoke the connect command. Note that this creates a ONE-WAY connection from the first to the second Area. To make a two-way connection, also connect the second area to the first.", 0x4004, nullptr);
// src: str "nav_disconnect" (dyninit rva 0x8b580)
static ConCommand g_nav_disconnect("nav_disconnect", FUN_009e1450, "To disconnect two Areas, mark an Area, highlight a second Area, then invoke the disconnect command. This will remove all connections between the two Areas.", 0x4004, nullptr);
// src: str "nav_splice" (dyninit rva 0x8b5d0)
static ConCommand g_nav_splice("nav_splice", FUN_009e1490, "To splice, mark an area, highlight a second area, then invoke the splice command to create a new, connected area between them.", 0x4004, nullptr);
// src: str "nav_crouch" (dyninit rva 0x8b620)
static ConCommand g_nav_crouch("nav_crouch", FUN_009e14d0, "Toggles the 'must crouch in this area' flag used by the AI system.", 0x4004, nullptr);
// src: str "nav_precise" (dyninit rva 0x8b670)
static ConCommand g_nav_precise("nav_precise", FUN_009e1510, "Toggles the 'dont avoid obstacles' flag used by the AI system.", 0x4004, nullptr);
// src: str "nav_jump" (dyninit rva 0x8b6c0)
static ConCommand g_nav_jump("nav_jump", FUN_009e1550, "Toggles the 'traverse this area by jumping' flag used by the AI system.", 0x4004, nullptr);
// src: str "nav_no_jump" (dyninit rva 0x8b710)
static ConCommand g_nav_no_jump("nav_no_jump", FUN_009e1590, "Toggles the 'dont jump in this area' flag used by the AI system.", 0x4004, nullptr);
// src: str "nav_avoid" (dyninit rva 0x8b760)
static ConCommand g_nav_avoid("nav_avoid", FUN_009e15d0, "Toggles the 'avoid this area when possible' flag used by the AI system.", 0x4004, nullptr);
// src: str "nav_strip" (dyninit rva 0x8b7b0)
static ConCommand g_nav_strip("nav_strip", FUN_009e1610, "Strips all Hiding Spots, Approach Points, and Encounter Spots from the current Area.", 0x4004, nullptr);
// src: str "nav_save" (dyninit rva 0x8b800)
static ConCommand g_nav_save("nav_save", FUN_009e1650, "Saves the current Navigation Mesh to disk.", 0x4004, nullptr);
// src: str "nav_load" (dyninit rva 0x8b850)
static ConCommand g_nav_load("nav_load", FUN_009e16f0, "Loads the Navigation Mesh for the current map.", 0x4004, nullptr);
// src: str "nav_load_aaquad" (dyninit rva 0x8b8a0)
static ConCommand g_nav_load_aaquad("nav_load_aaquad", FUN_009e18d0, "Loads the Navigation Mesh for the current map.", 0x4004, nullptr);
// src: str "nav_load_polyclip" (dyninit rva 0x8b8f0)
static ConCommand g_nav_load_polyclip("nav_load_polyclip", FUN_009e18e0, "Loads the Navigation Mesh for the current map.", 0x4004, nullptr);
// src: str "nav_load_recast" (dyninit rva 0x8b940)
static ConCommand g_nav_load_recast("nav_load_recast", FUN_009e18f0, "Loads the Navigation Mesh for the current map.", 0x4004, nullptr);
// src: str "nav_toggle_place_mode" (dyninit rva 0x8b9e0)
static ConCommand g_nav_toggle_place_mode("nav_toggle_place_mode", FUN_009e19f0, "Toggle the editor into and out of Place mode. Place mode allows labelling of Area with Place names.", 0x4004, nullptr);
// src: str "nav_set_place_mode" (dyninit rva 0x8ba30)
static ConCommand g_nav_set_place_mode("nav_set_place_mode", FUN_009e1a30, "Sets the editor into or out of Place mode. Place mode allows labelling of Area with Place names.", 0x4004, nullptr);
// src: str "nav_test_level_hull" (dyninit rva 0x8ba80)
static ConCommand g_nav_test_level_hull("nav_test_level_hull", FUN_009e1aa0, "Find entities that intrude into the nav mesh.  List those entities in console output, and display bounding boxes around them for a while.", 0x4004, nullptr);
// src: str "nav_test_level_hull_move" (dyninit rva 0x8bad0)
static ConCommand g_nav_test_level_hull_move("nav_test_level_hull_move", FUN_009e1af0, "", 0x4004, nullptr);
// src: str "nav_corner_select" (dyninit rva 0x8bb20)
static ConCommand g_nav_corner_select("nav_corner_select", FUN_009e1b00, "Select a corner of the currently marked Area. Use multiple times to access all four corners.", 0x4004, nullptr);
// src: str "nav_corner_raise" (dyninit rva 0x8bb70)
static ConCommand g_nav_corner_raise("nav_corner_raise", FUN_009e1b40, "Raise the selected corner of the currently marked Area.", 0x4004, nullptr);
// src: str "nav_corner_lower" (dyninit rva 0x8bbc0)
static ConCommand g_nav_corner_lower("nav_corner_lower", FUN_009e1b90, "Lower the selected corner of the currently marked Area.", 0x4004, nullptr);
// src: str "nav_corner_place_on_ground" (dyninit rva 0x8bc10)
static ConCommand g_nav_corner_place_on_ground("nav_corner_place_on_ground", FUN_009e1be0, "Places the selected corner of the currently marked Area on the ground.", 0x4004, nullptr);
// src: str "nav_warp_to_mark" (dyninit rva 0x8bc60)
static ConCommand g_nav_warp_to_mark("nav_warp_to_mark", FUN_009e1c30, "Warps the player to the marked area.", 0x4004, nullptr);
// src: str "nav_ladder_flip" (dyninit rva 0x8bcb0)
static ConCommand g_nav_ladder_flip("nav_ladder_flip", FUN_009e1c70, "Flips the selected ladder's direction.", 0x4004, nullptr);
// src: str "nav_test_test_ray_to_mesh" (dyninit rva 0x8bd00)
static ConCommand g_nav_test_test_ray_to_mesh("nav_test_test_ray_to_mesh", FUN_009e1db0, "Test CNavMesh::TestRayToMesh().  Args: nNumrays, flRayLength, flRadialOffset", 0x4004, nullptr);
// src: str "nav_generate" (dyninit rva 0x8bd50)
static ConCommand g_nav_generate("nav_generate", FUN_009e1e00, "Generate a Navigation Mesh for the current map and save it to disk.", 0x4004, nullptr);
// src: str "nav_generate_incremental" (dyninit rva 0x8bda0)
static ConCommand g_nav_generate_incremental("nav_generate_incremental", FUN_009e1e60, "Generate a Navigation Mesh for the current map and save it to disk.", 0x4004, nullptr);
// src: str "nav_analyze" (dyninit rva 0x8bdf0)
static ConCommand g_nav_analyze("nav_analyze", FUN_009e1ec0, "Re-analyze the current Navigation Mesh and save it to disk.", 0x4004, nullptr);
// src: str "nav_mark_walkable" (dyninit rva 0x8be90)
static ConCommand g_nav_mark_walkable("nav_mark_walkable", FUN_009e1ff0, "Mark the current location as a walkable position. These positions are used as seed locations when sampling the map to generate a Navigation Mesh.", 0x4004, nullptr);
// src: str "nav_clear_walkable_marks" (dyninit rva 0x8bee0)
static ConCommand g_nav_clear_walkable_marks("nav_clear_walkable_marks", FUN_009e2050, "Erase any previously placed walkable positions.", 0x4004, nullptr);
// src: str "nav_build_ladder" (dyninit rva 0x8c110)
static ConCommand g_nav_build_ladder("nav_build_ladder", FUN_009e29f0, "Attempts to build a nav ladder on the climbable surface under the cursor.", 0x4004, nullptr);
// src: str "nav_subdivide" (dyninit rva 0x8e410)
static ConCommand g_nav_subdivide("nav_subdivide", FUN_00a18030, "Subdivides all selected areas.", 0x4004, nullptr);
// src: str "nav_save_selected" (dyninit rva 0x8e4b0)
static ConCommand g_nav_save_selected("nav_save_selected", FUN_00a188d0, "Writes the selected set to disk for merging into another mesh via nav_merge_mesh.", 0x4004, nullptr);
