// src: console command "cl_dumpsplithacks", "Dump split screen workarounds." (client.dll:0x46b20); public Source SDK
//      game/client/cdll_client_int.cpp (the tree of the functions that ask for the local player).
#include "../../include/source2/client_command_args.h"
#include "../../include/source2/tier1/utlrbtree.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsgFormat, ...); // src: imp:tier0.dll!Msg

extern CUtlRBTree<const char*, int> g_Hacks; // src: client.dll:0x10b9c98

// client.dll:0x818910 (280 B)
void CC_cl_dumpsplithacks(const CCommandContext& context, const CCommand& args) {
    for (int i = g_Hacks.FirstInorder(); i != g_Hacks.InvalidIndex(); i = g_Hacks.NextInorder(i))
        Msg("%s\n", g_Hacks[i]);
}
