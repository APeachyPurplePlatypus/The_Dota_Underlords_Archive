// src: RTTI .?AVCDebugHistory@@ vtable slot 15 (+0x78); public Source SDK game/server/debughistory.cpp (CDebugHistory::Restore);
//      str "debugline"
// The entity takes the global handle again, then the text of every category is read back.
#include "source2/server_debug_history.h"
#include "source2/entity_handle_set.h"

// The two slots used here; csave_crestore.h has IRestore without its data methods. The names are those of the public Source SDK isaverestore.h, ReadData with the field name in front (client.dll:0x6f3ced).
class IRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual int ReadInt(); // slot 17 (+0x88)
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void ReadData(const char* pszName, void* pData, int nSize, int nBytesAvailable); // slot 41 (+0x148)
};

enum { DEBUG_HISTORY_VERSION = 6, MAX_HISTORY_CATEGORIES = 7 };

// server.dll:0x81bd40
int CDebugHistory::Restore(IRestore& restore) {
    SetHandleFromEntity(g_hDebugHistory, this);

    ClearHistories();

    int iVersion = restore.ReadInt();
    if (iVersion != DEBUG_HISTORY_VERSION)
        return 0;

    int iMaxCategorys = restore.ReadInt();
    int iCategories = iMaxCategorys < MAX_HISTORY_CATEGORIES ? iMaxCategorys : MAX_HISTORY_CATEGORIES;
    for (int i = 0; i < iCategories; i++) {
        CDebugHistoryChannel& history = m_Histories[i];
        int iSize = restore.ReadInt();
        history.m_pWritePos = history.m_szBuffer + iSize;
        restore.ReadData("debugline", history.m_szBuffer, iSize, 0);
    }

    return CBaseEntity::Restore(restore);
}
