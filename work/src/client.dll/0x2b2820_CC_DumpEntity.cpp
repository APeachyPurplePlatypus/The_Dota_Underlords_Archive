// src: str "cl_dumpentity", "Dumps info about an entity" (command registration, work/src/client.dll/ent_text_filter_instances.cpp),
//      "usage:  %s <entindex>\n", "%s:  no such entity index %s\n", "Worldspace Render Bounds: [%.2f %.2f %.2f] -> [%.2f %.2f %.2f]\n"
#include "source2/client_entity_index_lookup.h"
#include "source2/client_command_args.h"
#include "source2/tier1/utlsortvector.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszString);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

extern int LOG_DUMP_ENTITY_CHANNEL; // src: client.dll:0x114c5dc; guess: name

// guess: names. Collects the described fields of an entity and prints them in sorted order.
class CEntityFieldDumper {
public:
    CEntityFieldDumper(C_BaseEntity* pEntity, int nChannel) : m_pEntity(pEntity), m_nChannel(nChannel), m_nDepth(0) {}
    ~CEntityFieldDumper(); // src: client.dll:0x326ff0 (defined with Dump, next to the prediction copy commands)
    void Dump();           // src: client.dll:0x326a20

private:
    // client.dll:0x326ff0 destroys two strings of each element
    struct Field_t {
        uint64_t m_nSortKey;       // +0x00 guess: name
        CUtlString m_strName;      // +0x08 guess: name
        CUtlString m_strValue;     // +0x10 guess: name
        uint8_t m_Opaque18[0x18];  // +0x18 // RULE-EXCEPTION: filler-member, no field is read by a reconstructed function
    };
    static_assert(sizeof(Field_t) == 0x30, "Field_t size"); // client.dll:0x327011
    struct FieldLess {};

    CUtlSortVector<Field_t, FieldLess> m_Fields; // +0x00
    C_BaseEntity* m_pEntity;                     // +0x28
    int m_nChannel;                              // +0x30
    int m_nDepth;                                // +0x34
};

inline bool IsDormant(const C_BaseEntity* pEntity) { return (pEntity->m_pEntity->m_flags >> 7) & 1; } // guess: "Dormant: %d\n" prints this bit

// client.dll:0x2b2820
void CC_DumpEntity(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() != 2) {
        if (LoggingSystem_IsChannelEnabled(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING))
            LoggingSystem_Log(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING, "usage:  %s <entindex>\n", args[0]);
        return;
    }

    C_BaseEntity* pEntity = ClientEntityByIndex(V_atoi(args[1]));
    if (!pEntity) {
        if (LoggingSystem_IsChannelEnabled(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING))
            LoggingSystem_Log(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING, "%s:  no such entity index %s\n", args[0], args[1]);
        return;
    }

    Vector vecMins, vecMaxs;
    pEntity->GetRenderBoundsWorldspace(vecMins, vecMaxs);

    {
        CEntityFieldDumper dumper(pEntity, LOG_DUMP_ENTITY_CHANNEL);
        dumper.Dump();
    }

    if (LoggingSystem_IsChannelEnabled(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING))
        LoggingSystem_Log(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING, "Effects: %x\n", pEntity->m_fEffects);
    if (LoggingSystem_IsChannelEnabled(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING))
        LoggingSystem_Log(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING, "Dormant: %d\n", IsDormant(pEntity));
    if (LoggingSystem_IsChannelEnabled(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING))
        LoggingSystem_Log(LOG_DUMP_ENTITY_CHANNEL, LS_WARNING, "Worldspace Render Bounds: [%.2f %.2f %.2f] -> [%.2f %.2f %.2f]\n",
                          vecMins.x, vecMins.y, vecMins.z, vecMaxs.x, vecMaxs.y, vecMaxs.z);
}
