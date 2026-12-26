// src: console command "dump_secondary_scene_worlds", "Lists secondary scene worlds and ref counts" (registered by
//      client.dll:0x28290); str "Listing %d secondary scene worlds:\n", "%d: World: %s Refcount: %d\n"
#include "source2/client_command_args.h"
#include "source2/tier1/utlmap.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsgFormat, ...);

class CRenderGameSystem;
extern CRenderGameSystem* g_pRenderGameSystem; // src: client.dll:0x1131fd0 (the factory record 0x10abb18 "RenderGameSystem" holds its address)

// guess: class and method names; slot 14 is what the command prints after "World:"
class ISceneWorld {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0;
    virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual const char* GetDebugName() = 0; // slot 14 (+0x70)
};

struct SecondarySceneWorld_t { // guess: names, after the texts of the command
    ISceneWorld* m_pSceneWorld; // +0x00
    int32_t m_nRefCount;        // +0x08
};
// The scene worlds of the world groups other than the main one, by world group id (client.dll:0x2c2460 releases them).
extern CUtlMap<uint32_t, SecondarySceneWorld_t, int, CDefLess<uint32_t> > g_SecondarySceneWorlds; // src: client.dll:0x10abae8

// client.dll:0x2c2630 (364 B)
void CC_DumpSecondarySceneWorlds(const CCommandContext& context, const CCommand& args) {
    if (!g_pRenderGameSystem)
        return;

    Msg("Listing %d secondary scene worlds:\n", g_SecondarySceneWorlds.Count());
    FOR_EACH_MAP(g_SecondarySceneWorlds, i) {
        const SecondarySceneWorld_t& world = g_SecondarySceneWorlds[i];
        Msg("%d: World: %s Refcount: %d\n", i, world.m_pSceneWorld ? world.m_pSceneWorld->GetDebugName() : "", world.m_nRefCount);
    }
}
