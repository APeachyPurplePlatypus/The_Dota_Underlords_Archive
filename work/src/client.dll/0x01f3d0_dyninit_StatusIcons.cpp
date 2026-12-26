// FUN_01f3d0 (client.dll) src: str "file://{images}/buffstatus/stunned.png"
struct CUtlString {
    char* m_pString;
    CUtlString(const char* psz) { m_pString = 0; Set(psz); }
    void Set(const char* psz);
    ~CUtlString();
};
CUtlString g_StatusIcons[14] = {
    "", "", "", "file://{images}/buffstatus/stunned.png", "file://{images}/buffstatus/hexed.png", "", "", "",
    "file://{images}/buffstatus/silenced.png", "file://{images}/buffstatus/silenced.png",
    "file://{images}/buffstatus/rooted.png", "file://{images}/buffstatus/disarmed.png",
    "file://{images}/buffstatus/broken.png", "" };
