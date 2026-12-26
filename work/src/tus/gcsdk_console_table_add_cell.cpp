// CConsoleTableRow::AddCell: one more cell at the end of a row (server.dll:0xb4e1d0, client.dll:0xa9db20, 262 B)
// src: see source2/gcsdk_console_table.h; called by the four Add...Cell functions (server.dll:0xb4f050 among them)
#include "source2/gcsdk_console_table.h"

GCSDK::ConsoleTableCell_t* GCSDK::CConsoleTableRow::AddCell() {
    return &Element(AddToTail());
}
