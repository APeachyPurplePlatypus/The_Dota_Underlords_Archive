// src: client.dll SchemaClassOps Batch 6 R16:
//      0x87dc80 SchemaVirtualClassOpsWithFieldTypes<C_PointWorldText> (524 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"

class IPredictionCopyable { public: virtual void PredictionCopyStub(); };
class IParticlePropertyOuter { public: virtual void ParticlePropertyStub(); };

class C_BaseModelEntity {
public:
    C_BaseModelEntity(); // src: client.dll:0x5fe360
    virtual void* Schema_DynamicBinding();
    virtual ~C_BaseModelEntity();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_BaseModelEntity) == 0x38, "C_BaseModelEntity size");

class C_BaseModelEntityMI : public C_BaseModelEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint64_t m_aBody[(0x6e8 - 0x48) / 8];
};
static_assert(sizeof(C_BaseModelEntityMI) == 0x6e8, "C_BaseModelEntityMI size");

struct WorldTextColor {
    uint32_t m_rgba;
    WorldTextColor() : m_rgba(0) {}
};

struct WorldTextDepthOffset {
    float m_flVal;
    WorldTextDepthOffset& operator=(float v) { m_flVal = v; return *this; }
};

class C_PointWorldText : public C_BaseModelEntityMI {
public:
    uint64_t m_nBaseTail;                 // +0x6e8
    bool m_bForceRecreateNextUpdate;      // +0x6f0
    int32_t m_nTextFlags;                 // +0x6f4
    uint64_t m_pTextHandle;               // +0x6f8
    char m_messageText[512];              // +0x700..+0x8ff
    char m_FontName[64];                  // +0x900..+0x93f
    bool m_bEnabled;                      // +0x940
    bool m_bFullbright;                   // +0x941
    float m_flWorldUnitsPerPx;            // +0x944
    float m_flFontSize;                   // +0x948
    WorldTextDepthOffset m_flDepthOffset; // +0x94c
    WorldTextColor m_Color;               // +0x950
    int32_t m_nJustifyHorizontal;         // +0x954
    int32_t m_nJustifyVertical;           // +0x958
    int32_t m_nReorientMode;              // +0x95c

    C_PointWorldText()
        : m_pTextHandle(0)
        , m_bEnabled(false)
        , m_bFullbright(false)
        , m_nJustifyHorizontal(0)
        , m_nJustifyVertical(0)
        , m_nReorientMode(0)
    {
        m_flDepthOffset = 0.125f;
        m_bForceRecreateNextUpdate = false;
        m_nTextFlags = 0;
        m_flWorldUnitsPerPx = 0.0f;
        m_flFontSize = 0.0f;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct JustifyHFieldTag {};
        struct JustifyVFieldTag {};
        struct ReorientFieldTag {};
        SchemaAtomicTypeStorage<JustifyHFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextJustifyHorizontal_t");
        SchemaAtomicTypeStorage<JustifyVFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextJustifyVertical_t");
        SchemaAtomicTypeStorage<ReorientFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextReorientMode_t");
    }
};
static_assert(sizeof(C_PointWorldText) == 0x960, "C_PointWorldText size");

template void* SchemaVirtualClassOpsWithFieldTypes<C_PointWorldText>(int, void*, const void*);
