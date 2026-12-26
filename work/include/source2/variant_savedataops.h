#pragma once
// src: RTTI (.?AVCVariantSaveDataOps@@, .?AVISaveRestoreOps@@ in client.dll & server.dll)
//      str "Bad type %d in saved CVariant\n" @ 0xcabb50
// Canonical Source 2 CVariantSaveDataOps header.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

struct CVarVec3 {
    float x;
    float y;
    float z;
};
static_assert(sizeof(CVarVec3) == 0x0c, "CVarVec3 size");

struct CVarSymbol {
    const char* m_psz;
};
static_assert(sizeof(CVarSymbol) == 0x08, "CVarSymbol size");

struct CVarStringPool {
    void AllocString(CVarSymbol* pOut, const char* pszStr, int32_t nLen); // src: client.dll:0xa4cf20
};

struct CVarEntitySystem {
    uint8_t m_Opaque00[0x1e70];  // +0x0000..+0x1e70 // RULE-EXCEPTION: filler-member, opaque entity system prefix before string pool (+0x1e70)
    CVarStringPool m_StringPool; // +0x1e70

    const char* AllocPooledString(const char* pszStr) {
        int32_t nLen;
        if (!pszStr) {
            nLen = 0;
        } else if (*pszStr == '\0') {
            return nullptr;
        } else {
            nLen = static_cast<int32_t>(strlen(pszStr));
        }
        CVarSymbol out;
        m_StringPool.AllocString(&out, pszStr, nLen);
        return out.m_psz;
    }
};
static_assert(offsetof(CVarEntitySystem, m_StringPool) == 0x1e70, "CVarEntitySystem::m_StringPool");

extern CVarEntitySystem* g_pVarEntitySystem; // src: client.dll:0x111b040
extern char g_szVarTempBuf[512];             // src: client.dll:0x1130a70

struct CVarVariant {
    union {
        void* m_pPtr;
        const char* m_psz;
        uint64_t m_u64;
    };                    // +0x00
    uint16_t m_fieldType; // +0x08
    uint16_t m_flags;     // +0x0a

    void ToString(char* pBuf, int32_t nBufSize) const; // src: client.dll:0x08ec10
    void ReadVec3(CVarVec3* pOut) const;               // src: client.dll:0x71daa0

    const char* GetString() const {
        const char* pszRet;
        if (m_fieldType == 30) {
            pszRet = m_psz;
        } else if (m_fieldType == 2) {
            const char* psz = "";
            if (m_psz) {
                psz = m_psz;
            }
            pszRet = psz;
        } else {
            ToString(g_szVarTempBuf, 512);
            pszRet = g_szVarTempBuf;
        }
        return pszRet;
    }
};
static_assert(offsetof(CVarVariant, m_fieldType) == 0x08, "CVarVariant::m_fieldType");
static_assert(offsetof(CVarVariant, m_flags) == 0x0a, "CVarVariant::m_flags");
static_assert(sizeof(CVarVariant) == 0x10, "CVarVariant size");

struct CVarTypeDesc {
    uint8_t m_Opaque00[0x08];   // +0x00..+0x08 // RULE-EXCEPTION: filler-member, opaque typedescription prefix before fieldName (+0x08)
    const char* m_pszFieldName; // +0x08
};
static_assert(offsetof(CVarTypeDesc, m_pszFieldName) == 0x08, "CVarTypeDesc::m_pszFieldName");

struct CVarSaveFieldInfo {
    void* m_pField;            // +0x00
    void* m_pOwner;            // +0x08
    CVarTypeDesc* m_pTypeDesc; // +0x10
};
static_assert(offsetof(CVarSaveFieldInfo, m_pTypeDesc) == 0x10, "CVarSaveFieldInfo::m_pTypeDesc");

class IVarSave {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void WriteFields(const char* pName, const void* pBaseData, void* pMap, void* pDesc, int32_t nCount); // slot 6 (+0x30)
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12();
    virtual void WriteInt(const int32_t* pVal, int32_t nCount); // slot 13 (+0x68)
};

extern CVarTypeDesc g_VarBoolDesc;    // src: client.dll:0x102c1d0
extern CVarTypeDesc g_VarIntDesc;     // src: client.dll:0x102c240
extern CVarTypeDesc g_VarFloatDesc;   // src: client.dll:0x102c2b0
extern CVarTypeDesc g_VarEHandleDesc; // src: client.dll:0x102c320
extern CVarTypeDesc g_VarStringDesc;  // src: client.dll:0x102c390
extern CVarTypeDesc g_VarColorDesc;   // src: client.dll:0x102c400
extern CVarTypeDesc g_VarVectorDesc;  // src: client.dll:0x102c470
extern CVarTypeDesc g_VarQAngleDesc;  // src: client.dll:0x102c4e0
extern CVarTypeDesc g_VarUInt64Desc;  // src: client.dll:0x102c550

class IVarSaveRestoreOps {
public:
    virtual void Save(const CVarSaveFieldInfo& fieldInfo, IVarSave* pSave); // slot 0 (+0x00)
};

class CVariantSaveDataOps : public IVarSaveRestoreOps {
public:
    void Save(const CVarSaveFieldInfo& fieldInfo, IVarSave* pSave) override;
};
