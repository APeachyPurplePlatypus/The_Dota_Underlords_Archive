// Source 2 mathlib MatrixInverseGeneral (4x4 Gaussian elimination matrix inversion).
// src: public/mathlib/vmatrix.h, mathlib/vmatrix.cpp;
//      server.dll:0xb90c70 / client.dll:0xade730 (916 B, exact twin).

#include <math.h>
#include "source2/mathlib_vmatrix.h"

// server.dll:0xb90c70 (916 B), client.dll:0xade730 (916 B)
bool MatrixInverseGeneral(const VMatrix& src, VMatrix& dst) {
    int i, j, k;
    int iRowMap[4];
    float fRow[4][8];
    float* pRow;

    for (i = 0; i < 4; i++) {
        pRow = fRow[i];
        pRow[0] = src.m[i][0];
        pRow[1] = src.m[i][1];
        pRow[2] = src.m[i][2];
        pRow[3] = src.m[i][3];
        pRow[4] = 0.0f;
        pRow[5] = 0.0f;
        pRow[6] = 0.0f;
        pRow[7] = 0.0f;
        pRow[i + 4] = 1.0f;
        iRowMap[i] = i;
    }

    for (i = 0; i < 4; i++) {
        float fLargest = 0.000001f;
        int iLargest = -1;
        for (j = i; j < 4; j++) {
            float fTest = fabsf(fRow[iRowMap[j]][i]);
            if (fTest > fLargest) {
                iLargest = j;
                fLargest = fTest;
            }
        }
        if (iLargest == -1) {
            return false;
        }

        int iTemp = iRowMap[iLargest];
        iRowMap[iLargest] = iRowMap[i];
        iRowMap[i] = iTemp;

        pRow = fRow[iRowMap[i]];
        float fScale = 1.0f / pRow[i];
        for (k = 0; k < 8; k++) {
            pRow[k] *= fScale;
        }
        pRow[i] = 1.0f;

        for (j = 0; j < 4; j++) {
            if (j == i) {
                continue;
            }
            float* pRow2 = fRow[iRowMap[j]];
            float fNeg = -pRow2[i];
            for (k = 0; k < 8; k++) {
                pRow2[k] += pRow[k] * fNeg;
            }
            pRow2[i] = 0.0f;
        }
    }

    for (i = 0; i < 4; i++) {
        pRow = fRow[iRowMap[i]];
        dst.m[i][0] = pRow[4];
        dst.m[i][1] = pRow[5];
        dst.m[i][2] = pRow[6];
        dst.m[i][3] = pRow[7];
    }

    return true;
}
