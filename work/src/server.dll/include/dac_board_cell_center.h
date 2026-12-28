#pragma once
// World position of a board cell. Include it after the header that defines DACBoardCell_t (h4_dac_board_cell.h or dac_unit_search.h).
// src: server.dll:0x1219e0, 0x11f540, 0x133510, 0x2a4bc0, 0x0d0a30 (all expanded inline). guess: name

inline Vector BoardCellCenter(DACBoardCell_t cell)
{
    return Vector(float(cell.m_nColumn * 128 - 448), float(cell.m_nRow * 128 - 448), 0.0f);
}
