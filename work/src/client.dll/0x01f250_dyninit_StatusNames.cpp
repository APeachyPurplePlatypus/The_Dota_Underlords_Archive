// FUN_01f250 (client.dll) src: str "#dac_status_stunned"
struct CUtlString {
    char* m_pString;
    CUtlString(const char* psz) { m_pString = 0; Set(psz); }
    void Set(const char* psz);
    ~CUtlString();
};
CUtlString g_StatusNames[14] = {
    "", "", "", "#dac_status_stunned", "#dac_status_hexed", "", "", "",
    "#dac_status_muted", "#dac_status_silenced", "#dac_status_rooted", "#dac_status_disarmed", "#dac_status_break", "" };
