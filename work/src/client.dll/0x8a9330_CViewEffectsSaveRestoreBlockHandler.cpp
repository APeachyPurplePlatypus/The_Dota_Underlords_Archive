// src: RTTI .?AVCViewEffectsSaveRestoreBlockHandler@@ (client.dll vtable 0xe9ca50); public Source SDK 2013
//      game/client/view_effects.cpp and public/isaverestore.h.
//   Save (0x8a9330, 232 B), Restore (0x8a9470, 259 B).
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_vieweffects.h"

// public SDK isaverestore.h; slot order from the vtable client.dll:0xe9ca50
class ISaveRestoreBlockHandler {
public:
    virtual const char* GetBlockName() = 0; // slot 0: client.dll:0x8a9320

    virtual void PreSave(void* pSaveRestoreData) = 0;       // slot 1
    virtual void Save(ISaveFull* pSave) = 0;                // slot 2
    virtual void WriteSaveHeaders(ISaveFull* pSave) = 0;    // slot 3: client.dll:0x8a9420
    virtual void PostSave() = 0;                            // slot 4

    virtual void PreRestore() = 0;                          // slot 5
    virtual void ReadRestoreHeaders(IRestoreEmptyFields* pRestore) = 0; // slot 6: client.dll:0x8a9440
    virtual void Restore(IRestoreEmptyFields* pRestore, int nSpawnGroup, bool createPlayers) = 0; // slot 7 guess: the int's name
    virtual void PostRestore() = 0;                         // slot 8
};

class CViewEffectsSaveRestoreBlockHandler : public ISaveRestoreBlockHandler {
public:
    virtual const char* GetBlockName();
    virtual void PreSave(void* pSaveRestoreData);
    virtual void Save(ISaveFull* pSave);
    virtual void WriteSaveHeaders(ISaveFull* pSave);
    virtual void PostSave();
    virtual void PreRestore();
    virtual void ReadRestoreHeaders(IRestoreEmptyFields* pRestore);
    virtual void Restore(IRestoreEmptyFields* pRestore, int nSpawnGroup, bool createPlayers);
    virtual void PostRestore();

private:
    bool m_fDoLoad; // +0x08
};

// client.dll:0x8a9330 (232 B)
void CViewEffectsSaveRestoreBlockHandler::Save(ISaveFull* pSave)
{
    GetViewEffects()->Save(pSave);
}

// client.dll:0x8a9470 (259 B)
void CViewEffectsSaveRestoreBlockHandler::Restore(IRestoreEmptyFields* pRestore, int nSpawnGroup, bool createPlayers)
{
    if (m_fDoLoad) {
        GetViewEffects()->Restore(pRestore, createPlayers);
    }
}
