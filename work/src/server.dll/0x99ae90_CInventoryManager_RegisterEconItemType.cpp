// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CInventoryManager; str "BuildCacheSubscribed(CEconItem)" (server.dll:0x99ae90)
// Registers the CEconItem shared-object type factory with the GC client's SO cache.
class CSharedObject;
CSharedObject* CreateEconItem();   // server.dll:0x9cdd20, allocates a 0x50-byte CEconItem
void RegisterSharedObjectType(int nTypeID, CSharedObject* (*pfnFactory)(), int nFlags, const char* pszName,
                              const char* pszBuildCache, const char* pszCreate, const char* pszUpdate);
class CInventoryManager {
public:
    bool RegisterEconItemType();
};
bool CInventoryManager::RegisterEconItemType()
{
    RegisterSharedObjectType(1, &CreateEconItem, 0, "CEconItem",
                             "BuildCacheSubscribed(CEconItem)", "Create(CEconItem)", "Update(CEconItem)");
    return true;
}
