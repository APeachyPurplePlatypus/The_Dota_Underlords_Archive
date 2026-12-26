// src: str "C:\buildworker\dac_rel_win64\build\src\schemalib\schemaclassinfo.cpp",
//          "CSchemaClassInfo::ReportClassError", "MClassHasCustomAlignedNewDelete",
//          "[RESPONSELIB] %s\n", "(null)".
// Reconstructed Source 2 schemalib, responselib, and resource-handle TU.

#include "source2/schemalib_p20.h"

// 1. CResourceBindingHandle::~CResourceBindingHandle (server:0xbd8380 / client:0xbf5240, 72 B x 2)
CResourceBindingHandle::~CResourceBindingHandle() {
    if (m_hResource) {
        static_cast<IFileSystemHandles&>(*g_pGameFileSystem).ReleaseHandle(m_hResource);
        m_hResource = nullptr;
    }
    delete m_pSubObj;
}

// 2. CResponseSystemLogger::ResponseWarning (server:0xbd9480 / client:0xbf5290, 136 B x 2)
void CResponseSystemLogger::ResponseWarning(const char* pszFormat, ...) {
    va_list args;
    va_start(args, pszFormat);
    CResponseLibBuffer buf(0, 0, CUtlBuffer::TEXT_BUFFER | CUtlBuffer::CONTAINS_CRLF);
    buf.VPrintf(pszFormat, args);
    va_end(args);

    const char* pszMsg = static_cast<const char*>(buf.Base());
    Warning("[RESPONSELIB] %s\n", pszMsg ? pszMsg : "(null)");
}

// 4. CSchemaClassInfo::AllocateInstance (server:0xbd9ad0 / client:0xbf56d0, 230 B x 2)
void* CSchemaClassInfo::AllocateInstance() const {
    if (!m_pfnHelper) {
        ReportClassError("Cannot allocate abstract class");
    }

    bool bSafeAlign = ((m_nSize & 0xf) == 0) ? (m_nAlignOf <= 16) : (m_nAlignOf <= 8);
    if (!bSafeAlign) {
        SchemaMetadataList_t meta;
        meta.m_nCount = m_nStaticMetadataCount;
        meta.m_pEntries = m_pStaticMetadata;
        if (!meta.HasMetadata("MClassHasCustomAlignedNewDelete")) {
            int nBases = m_nBaseClassCount;
            for (int i = 0; i < nBases; ++i) {
                const SchemaBaseClassInfo_t& base = m_pBaseClasses[i];
                if (base.m_pClass->HasMetadata("MClassHasCustomAlignedNewDelete", 2, nullptr)) {
                    goto do_alloc;
                }
            }
            ReportClassError("Not safe to 'new' this class due to alignment requirements");
        }
    }

do_alloc:
    SchemaClassHelperFn_t pfn = m_pfnHelper;
    void* pObj = pfn(2, nullptr, nullptr);
    if (!pObj) {
        ReportClassError("Cannot allocate abstract class");
    }
    return pObj;
}

// 5. CSchemaClassInfo::ConstructInPlace (server:0xbd9bc0 / client:0xbf57c0, 54 B x 2)
void* CSchemaClassInfo::ConstructInPlace(void* pMem) const {
    if (m_pfnHelper) {
        void* pObj = m_pfnHelper(4, pMem, nullptr);
        if (pObj) {
            return pObj;
        }
    }
    ReportClassError("Cannot construct abstract class");
}

// 6. CSchemaClassInfo::DeduceForClass (server:0xbd9c00, 54 B)
void* CSchemaClassInfo::DeduceForClass(void* pMem) const {
    if (m_pfnHelper) {
        void* pObj = m_pfnHelper(6, pMem, nullptr);
        if (pObj) {
            return pObj;
        }
    }
    ReportClassError("Cannot deduce for class");
}

// 7. CSchemaClassInfo::DestructInPlace (server:0xbd9c40 / client:0xbf5800, 54 B x 2)
void* CSchemaClassInfo::DestructInPlace(void* pMem) const {
    if (m_pfnHelper) {
        void* pObj = m_pfnHelper(5, pMem, nullptr);
        if (pObj) {
            return pObj;
        }
    }
    ReportClassError("Cannot destruct abstract class");
}

// 8. CSchemaClassInfo::ReportClassError (server:0xbd9d40 / client:0xbf5900, 206 B x 2)
void CSchemaClassInfo::ReportClassError(const char* pszMsg) const {
    UTL_ERROR(
        "C:\\buildworker\\dac_rel_win64\\build\\src\\schemalib\\schemaclassinfo.cpp",
        0x15f,
        "CSchemaClassInfo::ReportClassError",
        "%s: %s\n",
        pszMsg,
        GetName());
}

// 9. CSchemaEnumInfo::FindEnumerator (server:0xbd9e50 / client:0xbf5a10, 112 B x 2, exact-refs)
const SchemaEnumeratorInfo_t* CSchemaEnumInfo::FindEnumerator(const char* pszName) const {
    for (uint16_t i = 0; i < m_nEnumeratorCount; ++i) {
        if (strcmp(m_pEnumerators[i].m_pszName, pszName) == 0) {
            return &m_pEnumerators[i];
        }
    }
    return nullptr;
}
