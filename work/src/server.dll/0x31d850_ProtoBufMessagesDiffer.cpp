// src: callers CDACServerGCSystem::SOUpdated (server.dll:0x31d470) and the lobby updates 0x31dde0, 0x31df50
#include <string>

#include "../../include/source2/gcsdk_pbso_p18.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // tier0.dll

// guess: name; writes one line for each field that differs and returns true when there is one
bool BDiffProtoBufMessages(const google::protobuf::Message& msgOld, const google::protobuf::Message& msgNew, std::string* pDiff); // server.dll:0x6d6490

// Prints what changes between two messages; returns false when they are equal. guess: name
// server.dll:0x31d850 (396 B)
bool ProtoBufMessagesDiffer(const google::protobuf::Message& msgOld, const google::protobuf::Message& msgNew) {
    std::string sDiff;
    if (BDiffProtoBufMessages(msgOld, msgNew, &sDiff)) {
        CUtlVector<char*, CUtlMemory<char*, int>> vecLines;
        V_SplitString(sDiff.c_str(), "\n", vecLines);
        for (const char* pszLine : vecLines) {
            Msg("%s\n", pszLine);
        }
        for (int i = 0; i < vecLines.Count(); i++) {
            g_pMemAlloc->Free(vecLines[i]);
        }
        return true;
    }
    return false;
}
