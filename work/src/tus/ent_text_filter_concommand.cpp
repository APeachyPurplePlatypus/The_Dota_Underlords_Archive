// src: str ("ent_text_filter", "cl_ent_text_filter", "ent_text_flags_active", "Entity System",
//      "Format: ent_filter <list of flags to toggle, or all/none, parsed in order>\n",
//      "Available: ", "ent_text_filter all", "ent_text_filter none", "ent_text_filter %s");
//      data table server.dll:0x1156310 / client.dll:0x1059610 (18 x 20 B entries);
//      concommand registration server.dll:0x0515d0 / client.dll:0x0215b0;
//      convar registration server.dll:0x051590 ("ent_text_flags_active");
//      log channel registration server.dll:0x093020 ("Entity System");
//      imp (tier0.dll!V_stricmp_fast, tier0.dll!g_pMemAlloc, tier0.dll!LoggingSystem_IsChannelEnabled,
//      tier0.dll!LoggingSystem_Log, tier0.dll!?LoggingSystem_Log@@...LoggingMetaData_t...).
// Reconstructed shared Source 2 `ent_text_filter` / `cl_ent_text_filter` console command handler:
//   server.dll:0x3a8ec0 (1,616 B) + client.dll:0x25e960 (1,616 B) = 3,232 B.
// Compiler: MSVC 14.29.30148 (`--profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_command_args.h"
#include "source2/logging_metadata.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/fmtstr.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
}

// Source 2 tier0/logging.h defines LS_DETAILED = 0, LS_MESSAGE = 1; shared tier1/utlmemory.h omits LS_DETAILED.
static const LoggingSeverity_t kLogSeverityMessage = static_cast<LoggingSeverity_t>(1);

#define ENT_TEXT_LOG_MSG(channel, ...) \
    (LoggingSystem_IsChannelEnabled(channel, kLogSeverityMessage) \
         ? LoggingSystem_Log(channel, kLogSeverityMessage, __VA_ARGS__) \
         : LR_CONTINUE)

extern int LOG_ENTITY_SYSTEM;     // src: server.dll:0x1253a4c ("Entity System", 0x093020)
extern ConVar ent_text_flags_active; // src: server.dll:0x12775d0 ("ent_text_flags_active", 0x051590)

struct EntTextFilterEntry_t { // guess: name
    uint32_t m_nBit;
    char m_szName[16];
};
static_assert(sizeof(EntTextFilterEntry_t) == 20, "EntTextFilterEntry_t size");

static const EntTextFilterEntry_t s_EntTextFilterTable[18] = {
    { 0x00001u, "name" },
    { 0x00002u, "globname" },
    { 0x00004u, "pos" },
    { 0x00008u, "fullpos" },
    { 0x00010u, "los" },
    { 0x00020u, "model" },
    { 0x00040u, "context" },
    { 0x00080u, "flags" },
    { 0x00100u, "effects" },
    { 0x00200u, "script" },
    { 0x00400u, "anim" },
    { 0x00800u, "phys" },
    { 0x01000u, "player" },
    { 0x02000u, "ai" },
    { 0x04000u, "other" },
    { 0x08000u, "cloth" },
    { 0x10000u, "graph_states" },
    { 0x20000u, "graph_param" },
};

enum EntTextFilterAction_t { // guess: name
    ENT_TEXT_FILTER_TOGGLE = 0,
    ENT_TEXT_FILTER_ADD = 1,
    ENT_TEXT_FILTER_REMOVE = 2,
};

// server.dll:0x3a8ec0 (1,616 B), client.dll:0x25e960 (1,616 B)
void CC_EntTextFilter(const CCommandContext& context, const CCommand& args) { // guess: name
    bool bShowHelp = false;
    if (args.ArgC() > 1) {
        for (int i = 1; i < args.ArgC(); i++) {
            if (V_stricmp_fast(args.Arg(i), "help") == 0) {
                bShowHelp = true;
            } else if (V_stricmp_fast(args.Arg(i), "all") == 0) {
                ent_text_flags_active.SetValue(-1);
            } else if (V_stricmp_fast(args.Arg(i), "none") == 0) {
                ent_text_flags_active.SetValue(0);
            } else {
                const char* pszArg = args.Arg(i);
                int nMode = ENT_TEXT_FILTER_TOGGLE;
                switch (*pszArg) {
                case '+':
                    nMode = ENT_TEXT_FILTER_ADD;
                    pszArg++;
                    break;
                case '-':
                    nMode = ENT_TEXT_FILTER_REMOVE;
                    pszArg++;
                    break;
                }

                for (int j = 0; j < sizeof(s_EntTextFilterTable) / sizeof(s_EntTextFilterTable[0]); j++) {
                    if (V_stricmp_fast(pszArg, s_EntTextFilterTable[j].m_szName) == 0) {
                        int nFlags = ent_text_flags_active.GetInt();
                        uint32_t nBit = s_EntTextFilterTable[j].m_nBit;
                        bool bEnable = (nFlags & nBit) == 0;
                        if (nMode == ENT_TEXT_FILTER_ADD) {
                            bEnable = true;
                        } else if (nMode == ENT_TEXT_FILTER_REMOVE) {
                            bEnable = false;
                        }
                        if (bEnable) {
                            nFlags |= nBit;
                        } else {
                            nFlags &= ~nBit;
                        }
                        ent_text_flags_active.SetValue(nFlags);
                    }
                }
            }
        }
        if (!bShowHelp) {
            return;
        }
    }

    ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM,
                     "Format: ent_filter <list of flags to toggle, or all/none, parsed in order>\n");
    ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, "Available: ");
    ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, "      ");
    ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, &CLoggingCommandLinkMetaData("ent_text_filter all"), Color(180, 180, 255, 255),
                     "all");
    ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, "          ");
    ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, &CLoggingCommandLinkMetaData("ent_text_filter none"),
                     Color(180, 180, 255, 255), "none");
    ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, "\n");
    for (int j = 0; j < sizeof(s_EntTextFilterTable) / sizeof(s_EntTextFilterTable[0]); j++) {
        ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM,
                         &CLoggingCommandLinkMetaData(CFmtStr("ent_text_filter %s", s_EntTextFilterTable[j].m_szName)),
                         Color(180, 180, 255, 255), "%9s", s_EntTextFilterTable[j].m_szName);
        ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, "  ");
        if (j % 6 == 5) {
            ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, "\n");
        }
    }
    ENT_TEXT_LOG_MSG(LOG_ENTITY_SYSTEM, "\n");
}
