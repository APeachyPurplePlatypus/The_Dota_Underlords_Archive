#include "source2/client_entities.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/mathlib_vecmat.h"

// src: guess - QAngle interpolation via the shortest rotation between camera orientations.
static QAngle Lerp(float fraction, const QAngle& start, const QAngle& end)
{
    if (start == end)
        return start;

    Quaternion from, to, rotation;
    AngleQuaternion(start, from);
    AngleQuaternion(end, to);
    QuaternionSlerp(from, to, fraction, rotation);

    QAngle angles;
    QuaternionAngles(rotation, angles);
    return angles;
}

// src: RTTI CBaseCameraManager slot 22, client.dll:0x817680. Guess: method name.
const QAngle& CBaseCameraManager::GetCameraAngles()
{
    if (!m_pActiveCamera)
        return vec3_angle;

    static QAngle s_angles;
    if (IsTransitioning()) {
        s_angles = Lerp(GetTransitionFraction(), m_pPreviousCamera->GetCameraAngles(),
                        m_pActiveCamera->GetCameraAngles());
    } else {
        s_angles = m_pActiveCamera->GetCameraAngles();
    }
    return s_angles;
}
