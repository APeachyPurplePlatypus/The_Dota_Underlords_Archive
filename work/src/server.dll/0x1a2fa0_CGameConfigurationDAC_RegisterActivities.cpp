// src: RTTI CGameConfigurationDAC slot 26 (vtable entry server.dll:0xcceff0); strs "BaseActivity_t", "GameActivity_t", "server.dll"
#include "source2/game_config_dac.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/interfaces/ischemasystem.h"
#include "source2/schemalib_p20.h"

static const char* const SCHEMA_MODULE_NAME = "server.dll";

// guess: name
static inline void RegisterSchemaEnumActivities(const char* pszEnumName) {
    CSchemaEnumInfo* pEnum = g_pSchemaSystem->FindTypeScopeForModule(SCHEMA_MODULE_NAME)->FindDeclaredEnum(pszEnumName);
    if (!pEnum) {
        return;
    }
    const int nEnumerators = pEnum->m_nEnumeratorCount;
    for (int i = 0; i < nEnumerators; i++) {
        const SchemaEnumeratorInfo_t& enumerator = pEnum->m_pEnumerators[i];
        if (g_pAnimationSystem) {
            g_pAnimationSystem->RegisterActivityMapping(enumerator.m_pszName, enumerator.m_nValue);
        }
    }
}

// server.dll:0x1a2fa0 (278 B)
void CGameConfigurationDAC::OnPostBaseInit() {
    RegisterSchemaEnumActivities("BaseActivity_t");
    RegisterSchemaEnumActivities("GameActivity_t");
}
