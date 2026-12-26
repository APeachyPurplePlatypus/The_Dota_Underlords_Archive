// The function object that CEntity2SaveRestore::SaveGame_Finalize (name in its log text) runs when it returns.
// src: RTTI .?AV?$_Func_impl_no_alloc@V<lambda_e68276d7c1dead11ca818e2fe679c4d9>@@X$$V@std@@, created in server.dll:0x72cea0;
//      client.dll: lambda_380969eb77db198ee7ef8d8c28ff5ae7, created in client.dll:0x6f0890.
//      The original is a lambda; guess: its name here
#include <functional>

#include "source2/entity2saverestore.h"

struct ResetCurrentSave {
    void operator()() const { m_pSaveRestore->ResetCurrentSave(); }

    CEntity2SaveRestore* m_pSaveRestore;
};

// server.dll:0x771bf0 / client.dll:0x729600 (80 B): _Do_call
template class std::_Func_impl_no_alloc<ResetCurrentSave, void>;
