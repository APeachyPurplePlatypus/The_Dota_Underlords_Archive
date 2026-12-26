// src: str "translate3d( ", "rotate3d( ", "%sdeg", ", %sdeg", ", %sdeg )", "scale3d( ", ", %s", ", %s )" (client.dll:0xb33490)
// guess: appends one 3D transform as style text (name unknown; CStylePropertyTransform3D::GetValueAsString,
// client.dll:0xb4d140, calls it per transform). The kind is re-read through the virtual GetType for each test.
// Rotations are printed as Euler angles from the stored quaternion (QuaternionAngles, client.dll:0xadafe0).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w168_panorama_transform.h"

namespace panorama {

void FUN_00b33490(CFmtStr1024* pOut, const CTransform3D* pTransform) {
    if (pTransform->GetType() == k_ETransform3DTranslate) {
        const CTransformTranslate3D* pTranslate = static_cast<const CTransformTranslate3D*>(pTransform);
        pOut->Append("translate3d( ");
        FUN_00b337d0(pOut, pTranslate->GetX());
        pOut->Append(" ");
        FUN_00b337d0(pOut, pTranslate->GetY());
        pOut->Append(" ");
        FUN_00b337d0(pOut, pTranslate->GetZ());
        pOut->Append(" )");
    } else if (pTransform->GetType() == k_ETransform3DRotate) {
        const CTransformRotate3D* pRotate = static_cast<const CTransformRotate3D*>(pTransform);
        QAngle angles;
        QuaternionAngles(pRotate->GetRotation(), angles);
        pOut->Append("rotate3d( ");
        pOut->AppendFormat("%sdeg", FUN_b3d570(angles.x));
        pOut->AppendFormat(", %sdeg", FUN_b3d570(angles.y));
        pOut->AppendFormat(", %sdeg )", FUN_b3d570(angles.z));
    } else if (pTransform->GetType() == k_ETransform3DScale) {
        const CTransformScale3D* pScale = static_cast<const CTransformScale3D*>(pTransform);
        pOut->Append("scale3d( ");
        pOut->AppendFormat("%s", FUN_b3d570(pScale->GetX()));
        pOut->AppendFormat(", %s", FUN_b3d570(pScale->GetY()));
        pOut->AppendFormat(", %s )", FUN_b3d570(pScale->GetZ()));
    }
}

} // namespace panorama
