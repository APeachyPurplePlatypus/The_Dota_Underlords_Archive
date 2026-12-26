// client.dll: file-scope registration objects (name, data/callback, help, flags) built by one of a few constructors,
// then FUN_c2e670(destructor) is registered. One static object per function; names are shipped addresses.
// src: str "dac_test_minor_rank"
typedef void (*PFN)();
// guess: ctor FUN_bf8ea0
class CRegistration_bf8ea0 { public: CRegistration_bf8ea0(const char*, PFN, const char*, unsigned long long, PFN); ~CRegistration_bf8ea0(); };
// guess: ctor FUN_bf9050
class CRegistration_bf9050 { public: CRegistration_bf9050(const char*, PFN, const char*, int, unsigned long long); ~CRegistration_bf9050(); };
// guess: ctor FUN_bf9210
class CRegistration_bf9210 { public: CRegistration_bf9210(const char*, const void*, const char*, unsigned long long, const void*); ~CRegistration_bf9210(); };
// guess: ctor FUN_bf93c0
class CRegistration_bf93c0 { public: CRegistration_bf93c0(const char*, const void*, int, const char*); ~CRegistration_bf93c0(); };
// guess: ctor FUN_bf9440
class CRegistration_bf9440 { public: CRegistration_bf9440(const char*, const void*, int, const char*, PFN); ~CRegistration_bf9440(); };
// guess: ctor FUN_bf9620
class CRegistration_bf9620 { public: CRegistration_bf9620(const char*, const char*, int); ~CRegistration_bf9620(); };
extern const char g_data_d08200[];
extern const char g_data_d08218[];
extern const char g_data_d08df0[];
extern const char g_data_d300d4[];
extern const char g_data_10b5308[];
extern const char g_data_10b5310[];
extern const char g_data_10b5328[];
extern const char g_data_10b5330[];
extern const char g_data_10b5348[];
extern const char g_data_10b5350[];
extern void FUN_074100();
extern void FUN_28c480();
extern void FUN_2b6170();
extern void FUN_2b63a0();
extern void FUN_6c1f80();
extern void FUN_759e80();
extern void FUN_7f89b0();
extern void FUN_7f8a10();
extern void FUN_7fd8f0();
extern void FUN_826b10();
extern void FUN_826b20();
extern void FUN_82aaf0();
extern void FUN_82c860();
extern void FUN_8aa950();
extern void FUN_8aaa20();
extern void FUN_8b5c10();
extern void FUN_8b5d40();
extern void FUN_8b6690();
extern void FUN_8b70c0();
static CRegistration_bf9620 g_FUN_008220("dac_test_minor_rank", 0, 2);
static CRegistration_bf9620 g_FUN_008250("dac_test_major_rank", 0, 2);
static CRegistration_bf9620 g_FUN_008280("dac_enable_standard_test_rank_data", 0, 2);
static CRegistration_bf9620 g_FUN_008ef0("dac_profile_hide_bot_matches", 0, 0x80);
static CRegistration_bf9440 g_FUN_024290("show_visibility_boxes", g_data_d08218, 0x4000, "Enable or Disable debug display of visibility boxes", FUN_28c480);
static CRegistration_bf9440 g_FUN_027bd0("cl_phys_timescale", g_data_d08200, 0, "Scale time for physics", FUN_2b6170);
static CRegistration_bf9440 g_FUN_027c60("phys_parallel_islands", g_data_d08218, 0x2000, "Enable/Disable Parallel Island Solving", FUN_2b63a0);
static CRegistration_bf9440 g_FUN_038c30("dac_local_server_hnetconnection", g_data_d08218, 0, g_data_d08df0, FUN_6c1f80);
static CRegistration_bf9440 g_FUN_03c950("r_dota_bloom_compute_shader", g_data_d08218, 0, "Use compute shader for Bloom downsample", FUN_759e80);
static CRegistration_bf9620 g_FUN_03ddf0("r_enable_rigid_animation", 0, 2);
static CRegistration_bf9620 g_FUN_0409d0("cl_interpolate", "1.0f", 0x202);
static CRegistration_bf9210 g_FUN_040b40("iv_debug", g_data_10b5308, "Spew interpolated var info for entity.", 0, g_data_10b5310);
static CRegistration_bf9210 g_FUN_040b90("iv_interp", g_data_10b5328, "Spew interpolated var info for entity.", 0, g_data_10b5330);
static CRegistration_bf9210 g_FUN_040be0("iv_on", g_data_10b5348, "Spew both interpolated var debug info and history for entity.", 0, g_data_10b5350);
static CRegistration_bf93c0 g_FUN_041860("vr_fakevr_lockhands", 0, 0, "Lock Hands to current world position");
static CRegistration_bf93c0 g_FUN_0418a0("vr_debug_actions", 0, 0, "Debug digital action data.");
static CRegistration_bf9440 g_FUN_043640("gameinstructor_enable", g_data_d08200, 0x88, "Display in game lessons that teach new players.", FUN_7f89b0);
static CRegistration_bf9440 g_FUN_0436d0("sv_gameinstructor_disable", g_data_d08218, 0x2000, "Force all clients to disable their game instructors.", FUN_7f8a10);
static CRegistration_bf9440 g_FUN_043cf0("p2p_lockdown_game_server_trust_everyone", g_data_d300d4, 0x80, "Allow direct peer to peer connectivity with any players on the same game server. [0 = force off, 1 = force on, -1 = Engine Controlled]", FUN_7fd8f0);
static CRegistration_bf9440 g_FUN_043d40("p2p_lockdown_game_server_trust_friends", g_data_d300d4, 0x80, "Allow direct peer to peer connectivity with any steam friends on the same game server. [0 = force off, 1 = force on, -1 = Engine Controlled]", FUN_7fd8f0);
static CRegistration_bf9440 g_FUN_043d90("p2p_lockdown_game_server_trust_listenserver_host", g_data_d300d4, 0x80, "Allow direct peer to peer connectivity with the player running a listenserver you're connected to. And everyone connected to a listenserver you're running yourself. [0 = force off, 1 = force on, -1 = Engine Controlled]", FUN_7fd8f0);
static CRegistration_bf9440 g_FUN_046ac0("vprof_could_not_detect_vtrace", g_data_d08218, 0x20010, "The engine will set this to 1 if vprof_vtrace is enabled but VTrace itself was not detected.", FUN_074100);
static CRegistration_bf9440 g_FUN_047a00("joystick", g_data_d08218, 0x80, "True if the joystick is enabled, false otherwise.", FUN_826b20);
static CRegistration_bf8ea0 g_FUN_0497f0("joyadvancedupdate", FUN_826b10, g_data_d08df0, 0x80000000, 0);
static CRegistration_bf9050 g_FUN_04a350("thirdperson", FUN_82aaf0, "Switch to thirdperson camera.", 0x100004000, 0);
static CRegistration_bf9440 g_FUN_04abe0("joy_movement_stick", g_data_d08218, 0x1008080, "Which stick controls movement (0 is left stick)", FUN_82c860);
static CRegistration_bf93c0 g_FUN_04b100("cl_mouselook", g_data_d08200, 0x408280, "Set to 1 to use mouse for look, 0 for keyboard look. Cannot be set while connected to a server.");
static CRegistration_bf93c0 g_FUN_04e5e0("spec_autodirector", g_data_d08200, 0x80000008, "Auto-director chooses best view modes while spectating");
static CRegistration_bf9620 g_FUN_057e60("cl_overdraw_test", g_data_d08218, 0x5000);
static CRegistration_bf9440 g_FUN_058a50("r_drawdevvisualizers", g_data_d08218, 0x4000, "Render dev visualizers", FUN_8aa950);
static CRegistration_bf9440 g_FUN_058b40("fog_override", g_data_d08218, 0x4000, "Overrides the map's fog settings (-1 populates fog_ vars with map's values)", FUN_8aaa20);
static CRegistration_bf93c0 g_FUN_059220("voice_modenable", g_data_d08200, 0x80000080, "Enable/disable voice in this mod.");
static CRegistration_bf93c0 g_FUN_059ca0("closecaption", g_data_d08218, 0x1000280, "Enable close captioning.");
static CRegistration_bf93c0 g_FUN_059da0("cc_subtitles", g_data_d08218, 0x1000080, "If set, don't show sound effect captions, just voice overs (i.e., won't help hearing impaired players).");
static CRegistration_bf8ea0 g_FUN_05a330("cc_emit", FUN_8b5d40, "Emits a closed caption", 0, FUN_8b5c10);
static CRegistration_bf9440 g_FUN_05a470("cc_lang", g_data_d08df0, 0x80, "Current close caption language (emtpy = use game UI language)", FUN_8b6690);
static CRegistration_bf9440 g_FUN_05a560("_fov", g_data_d08218, 0, "Automates fov command to server.", FUN_8b70c0);
