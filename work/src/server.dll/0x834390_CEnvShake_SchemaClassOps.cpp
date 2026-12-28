// src: RTTI (.?AVCEnvShake@@, .?AVCPhysicsShake@@ in server.dll);
//      schema (work/schemas/server.dll.json: CEnvShake sizeof 0x490, base CPointEntity,
//              field 9 m_shakeCallback : CPhysicsShake @ +0x478);
//      str ("CPhysicsShake" @ server.dll:0xf16ef8);
//      reads work/include/source2/server_env_shake.h read-only.
// Reconstructed Source 2 server schema class ops for CEnvShake (server.dll:0x834390, 320 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_env_shake.h"
#include "source2/schemasystem/schema_class_binding.h"

// src: guess - generated schema class ops for CEnvShake (ops 0, 2..6); server.dll:0x834390 (320 B)
void* CEnvShake_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        SchemaClassFieldStorage<CEnvShake>::s_Fields[9].m_pSchemaType =
            pScope->FindType_DeclaredClass("CPhysicsShake");
        return pDst;
    }
    case 2:
        return SchemaClassNew<CEnvShake>();
    case 3:
        delete static_cast<CEnvShake*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<CEnvShake>(pDst);
    case 5:
        static_cast<CEnvShake*>(pDst)->~CEnvShake();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<CEnvShake*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}
