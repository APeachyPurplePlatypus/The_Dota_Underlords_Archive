// src: RTTI and str of the messages, see include/tool_event_handlers.h (the bodies). The answers of the server to the events of the tools.
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_entity_key_values.h"
#include "../../include/source2/server_entity_handle_lookup.h"

typedef CBaseEntity ToolEntity;
const bool IS_CLIENT_MODULE = false;
inline CBaseEntity* ToolEntityFromHandle(int nHandle) { // guess: name
    return EntityInstanceFromHandle(g_pEntityList, CBaseHandle(static_cast<uint32_t>(nHandle)));
}
#include "include/tool_event_handlers.h"
