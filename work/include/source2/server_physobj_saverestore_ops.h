#pragma once
// src: RTTI (.?AVCPhysObjSaveRestoreOps@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8ca440 (69 B), 0x8ca490 (69 B).
// Standalone Source 2 server CPhysObjSaveRestoreOps header.

#include <stddef.h>
#include <stdint.h>

#include "phys_saverestore_handler.h"

namespace PhysObjSaveRestoreDetail {

struct SaveRestoreFieldInfo_Phys {
    void* pField;                       // +0x00
    void* pOwner;                       // +0x08
    const typedescription_t* pTypeDesc; // +0x10
};

struct CSaveRestorePhysContext {
    uint64_t m_aSlots[0x348 / 8];
    CSharedBaseEntity* m_pCurrentEntityContext; // +0x348 public SDK CGameSaveRestoreInfo
};

class ISavePhys {
public:
    virtual void Sv00(); virtual void Sv01(); virtual void Sv02(); virtual void Sv03();
    virtual void Sv04(); virtual void Sv05(); virtual void Sv06(); virtual void Sv07();
    virtual void Sv08(); virtual void Sv09(); virtual void Sv10(); virtual void Sv11();
    virtual void Sv12(); virtual void Sv13(); virtual void Sv14(); virtual void Sv15();
    virtual void Sv16(); virtual void Sv17(); virtual void Sv18(); virtual void Sv19();
    virtual void Sv20(); virtual void Sv21(); virtual void Sv22(); virtual void Sv23();
    virtual void Sv24(); virtual void Sv25(); virtual void Sv26(); virtual void Sv27();
    virtual void Sv28(); virtual void Sv29(); virtual void Sv30(); virtual void Sv31();
    virtual void Sv32(); virtual void Sv33(); virtual void Sv34(); virtual void Sv35();
    virtual void Sv36(); virtual void Sv37(); virtual void Sv38(); virtual void Sv39();
    virtual void Sv40(); virtual void Sv41(); virtual void Sv42(); virtual void Sv43();
    virtual void Sv44(); virtual void Sv45(); virtual void Sv46(); virtual void Sv47();
    virtual void Sv48(); virtual void Sv49(); virtual void Sv50(); virtual void Sv51();
    virtual void Sv52(); virtual void Sv53(); virtual void Sv54(); virtual void Sv55();
    virtual void Sv56(); virtual void Sv57(); virtual void Sv58(); virtual void Sv59();
    virtual void Sv60(); virtual void Sv61(); virtual void Sv62(); virtual void Sv63();
    virtual void Sv64(); virtual void Sv65(); virtual void Sv66(); virtual void Sv67();
    virtual void Sv68(); virtual void Sv69(); virtual void Sv70(); virtual void Sv71();
    virtual void Sv72(); virtual void Sv73(); virtual void Sv74(); virtual void Sv75();
    virtual void Sv76(); virtual void Sv77(); virtual void Sv78(); virtual void Sv79();
    virtual void Sv80(); virtual void Sv81(); virtual void Sv82(); virtual void Sv83();
    virtual void Sv84(); virtual void Sv85(); virtual void Sv86();
    virtual CSaveRestorePhysContext* GetGameSaveRestoreInfo(); // slot 87 (+0x2b8)
};

class IRestorePhys {
public:
    virtual void Rs00(); virtual void Rs01(); virtual void Rs02(); virtual void Rs03();
    virtual void Rs04(); virtual void Rs05(); virtual void Rs06(); virtual void Rs07();
    virtual void Rs08(); virtual void Rs09(); virtual void Rs10(); virtual void Rs11();
    virtual void Rs12(); virtual void Rs13(); virtual void Rs14(); virtual void Rs15();
    virtual void Rs16(); virtual void Rs17(); virtual void Rs18(); virtual void Rs19();
    virtual void Rs20(); virtual void Rs21(); virtual void Rs22(); virtual void Rs23();
    virtual void Rs24(); virtual void Rs25(); virtual void Rs26(); virtual void Rs27();
    virtual void Rs28(); virtual void Rs29(); virtual void Rs30(); virtual void Rs31();
    virtual void Rs32(); virtual void Rs33(); virtual void Rs34(); virtual void Rs35();
    virtual void Rs36(); virtual void Rs37(); virtual void Rs38(); virtual void Rs39();
    virtual void Rs40(); virtual void Rs41(); virtual void Rs42(); virtual void Rs43();
    virtual void Rs44(); virtual void Rs45(); virtual void Rs46(); virtual void Rs47();
    virtual void Rs48(); virtual void Rs49(); virtual void Rs50(); virtual void Rs51();
    virtual void Rs52(); virtual void Rs53(); virtual void Rs54(); virtual void Rs55();
    virtual void Rs56(); virtual void Rs57(); virtual void Rs58(); virtual void Rs59();
    virtual void Rs60();
    virtual CSaveRestorePhysContext* GetGameSaveRestoreInfo(); // slot 61 (+0x1e8)
};

} // namespace PhysObjSaveRestoreDetail

// ---- CPhysObjSaveRestoreOps ----
class CPhysObjSaveRestoreOps {
public:
    virtual void Save(const PhysObjSaveRestoreDetail::SaveRestoreFieldInfo_Phys& fieldInfo, PhysObjSaveRestoreDetail::ISavePhys* pSave);          // server.dll:0x8ca440 (69 B)
    virtual void Restore(const PhysObjSaveRestoreDetail::SaveRestoreFieldInfo_Phys& fieldInfo, PhysObjSaveRestoreDetail::IRestorePhys* pRestore); // server.dll:0x8ca490 (69 B)

    int32_t m_nPhysObjType; // +0x08
};
static_assert(offsetof(CPhysObjSaveRestoreOps, m_nPhysObjType) == 0x08, "m_nPhysObjType");
