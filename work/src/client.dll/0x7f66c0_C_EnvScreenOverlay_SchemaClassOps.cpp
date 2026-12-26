// src: RTTI .?AVC_EnvScreenOverlay@@; schema class binding C_EnvScreenOverlay (sizeof 0x568, 9 fields)
// client.dll:0x7f66c0 (284 B) schema class ops of C_EnvScreenOverlay (ops 2..6). The inline constructor calls
// C_BaseEntity() 0x7c41e0, zeroes the ten overlay names one by one (CUtlSymbolLarge default constructor) and then
// m_flStartTime / m_iDesiredOverlay / m_bIsActive.
#include "source2/client_env_screen_overlay.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<C_EnvScreenOverlay>(int, void*, const void*);
