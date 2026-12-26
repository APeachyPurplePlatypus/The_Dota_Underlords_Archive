// src: str "Line %d at \"%s\": " / "Line %d: " (client.dll 0xcb8c78 / 0xcb8c90)
// client.dll:0xab2e90 CKV3TextParserV2::Error (client copy; message pieces appended separately, 267 B, chained)
#include "../host.dll/kv3_textparser_common.h"

void CKV3TextParserV2::Error(const char* pszMsg) {
    m_bSuccess = false;
    CParserToken tok;
    if (m_pError) {
        if (m_Lexer.PeekTokenText(0, &tok)) {
            *m_pError += CFmtStrN256("Line %d at \"%s\": ", m_Lexer.GetCurrentLine(), tok.GetString()).Access();
        } else {
            *m_pError += CFmtStrN256("Line %d: ", m_Lexer.GetCurrentLine()).Access();
        }
        *m_pError += pszMsg;
        *m_pError += "\n";
    }
}
