// src: public Source SDK game/server/baseanimating.cpp (ScriptGetAttachmentOrigin, ScriptGetAttachmentAngles);
//      str "ScriptGetAttachmentOrigin", "ScriptGetAttachmentAngles", "ScriptGetAttachmentForward" (their script descriptions)
#include "source2/server_entities.h"
#include "source2/mathlib_types.h"

void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles); // src: server.dll:0xb8c030

// public Source SDK mathlib_base.cpp MatrixGetColumn, mathlib.h MatrixPosition
inline void MatrixGetColumn(const matrix3x4_t& in, int column, Vector& out) {
    out.x = in[0][column];
    out.y = in[1][column];
    out.z = in[2][column];
}
inline void MatrixPosition(const matrix3x4_t& matrix, Vector& position) { MatrixGetColumn(matrix, 3, position); }

// Origin and angles of an attachment in the world; without the test for a missing attachment that the public SDK has
inline void GetAttachmentOriginAndAngles(CBaseAnimating* pAnimating, int iAttachment, Vector& absOrigin, QAngle& absAngles) { // guess: name
    matrix3x4_t attachmentToWorld;
    pAnimating->CBaseAnimating::GetAttachment(iAttachment, attachmentToWorld);
    MatrixAngles(attachmentToWorld, absAngles);
    MatrixPosition(attachmentToWorld, absOrigin);
}

inline bool CBaseAnimating::GetAttachment(uint8_t nAttachment, matrix3x4_t& attachmentToWorld) {
    return m_pGameSceneNode->GetSkeletonInstance()->GetAttachment(nAttachment, attachmentToWorld);
}

// server.dll:0x6f4500 (255 B)
const Vector& CBaseAnimating::ScriptGetAttachmentOrigin(int iAttachment) {
    static Vector absOrigin;
    static QAngle qa;
    GetAttachmentOriginAndAngles(this, iAttachment, absOrigin, qa);
    return absOrigin;
}

// server.dll:0x6f4600 (347 B)
const Vector& CBaseAnimating::ScriptGetAttachmentAngles(int iAttachment) {
    static Vector absOrigin;
    static Vector absAngles;
    static QAngle qa;
    GetAttachmentOriginAndAngles(this, iAttachment, absOrigin, qa);
    absAngles.x = qa.x;
    absAngles.y = qa.y;
    absAngles.z = qa.z;
    return absAngles;
}

// server.dll:0x6f4760 (280 B)
const Vector& CBaseAnimating::ScriptGetAttachmentForward(int iAttachment) {
    static Vector absOrigin;
    static Vector vecForward;
    matrix3x4_t attachmentToWorld;
    CBaseAnimating::GetAttachment(iAttachment, attachmentToWorld);
    MatrixPosition(attachmentToWorld, absOrigin);
    MatrixGetColumn(attachmentToWorld, 0, vecForward);
    return vecForward;
}
