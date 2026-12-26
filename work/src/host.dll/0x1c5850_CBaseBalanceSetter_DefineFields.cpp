// src: str "set_base"
// host.dll 0x1c5850: registers the two field names "set_base" (0) and "set_balance" (1) on a schema.
struct CFieldSchema {
    void AddField(int nIndex, const char *pszName);
};
struct CBaseBalanceSetter {
    CFieldSchema m_Schema;
    bool DefineFields();
};
bool CBaseBalanceSetter::DefineFields() {
    m_Schema.AddField(0, "set_base");
    m_Schema.AddField(1, "set_balance");
    return true;
}
