#include "Camera.hpp"

#include "../../../external/glm/glm/glm.hpp"
#include "../../../external/glm/glm/gtc/matrix_transform.hpp"
#include "../../../external/glm/glm/gtc/type_ptr.hpp"


BlockResult BlockCamera::Create(int WindowWidth, int WindowHeight, FloatVector3 CameraPosition, FloatVector3 CameraTarget, FloatVector3 Rotation, float NearPlane, float FarPlane, bool LookAtTarget, bool Orthographic)
{
    return Update(WindowWidth, WindowHeight, CameraPosition, CameraTarget, Rotation, NearPlane, FarPlane, LookAtTarget, Orthographic);
}


BlockResult BlockCamera::Update(int WindowWidth, int WindowHeight, FloatVector3 CameraPosition, FloatVector3 CameraTarget, FloatVector3 Rotation, float NearPlane, float FarPlane, bool LookAtTarget, bool Orthographic)
{
    Width = WindowWidth;
    Height = WindowHeight;

    if (Width <= 0 || Height <= 0)
    {
        return BLOCK_ERR_INVALID_PARAM;
    }

    if (NearPlane <= 0.0f || FarPlane <= NearPlane)
    {
        return BLOCK_ERR_INVALID_PARAM;
    }

    const float Aspect = static_cast<float>(Width) / static_cast<float>(Height);
    const glm::vec3 WorldUp(0.0f, 0.0f, 1.0f);
    const glm::vec3 GLMPosition = ToGlmVector3(CameraPosition);

    glm::vec3 GLMForward;
    glm::vec3 GLMTarget;

    if (LookAtTarget)
    {
        GLMTarget = ToGlmVector3(CameraTarget);

        if (glm::length(GLMTarget - GLMPosition) < 0.0001f)
        {
            return BLOCK_ERR_INVALID_PARAM;
        }

        GLMForward = glm::normalize(GLMTarget - GLMPosition);
    }
    else
    {
        // Rotation: x = roll, y = pitch, z = yaw (degrees)
        float Pitch = Rotation.y;
        if (Pitch >  89.0f) Pitch =  89.0f;
        if (Pitch < -89.0f) Pitch = -89.0f;

        const float YawRad   = glm::radians(Rotation.z);
        const float PitchRad = glm::radians(Pitch);

        GLMForward = glm::vec3(cosf(YawRad) * cosf(PitchRad), sinf(YawRad) * cosf(PitchRad), sinf(PitchRad));

        GLMTarget = GLMPosition + GLMForward;
    }

    glm::vec3 GLMRight = glm::cross(WorldUp, GLMForward);

    // looking straight along WorldUp
    if (glm::length(GLMRight) < 0.0001f)
    {
        return BLOCK_ERR_INVALID_PARAM;
    }
    GLMRight = glm::normalize(GLMRight);

    glm::vec3 GLMUp = glm::cross(GLMForward, GLMRight);

    // roll: tilt Right and Up around Forward
    const glm::mat4 RollMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(Rotation.x), GLMForward);
    GLMRight = glm::vec3(RollMatrix * glm::vec4(GLMRight, 0.0f));
    GLMUp    = glm::vec3(RollMatrix * glm::vec4(GLMUp,    0.0f));

    Position   = CameraPosition;
    Target     = FromGlmVector3(GLMTarget);
    Near       = NearPlane;
    Far        = FarPlane;
    Forward    = FromGlmVector3(GLMForward);
    Direction  = FromGlmVector3(-GLMForward);
    Right      = FromGlmVector3(GLMRight);
    Up         = FromGlmVector3(GLMUp);
    if (Orthographic)
    {
        const float HalfW = static_cast<float>(Width)  * 0.5f;
        const float HalfH = static_cast<float>(Height) * 0.5f;

        View = glm::translate(glm::mat4(1.0f), glm::vec3(HalfW - CameraPosition.x, HalfH - CameraPosition.y, 0.0f));

        Projection = glm::orthoLH_NO(0.0f, static_cast<float>(Width), static_cast<float>(Height), 0.0f, -1.0f, 1.0f);

        Position = CameraPosition;
        return BLOCK_SUCCESS_TRUE;
    }
    else
    {
        View       = glm::lookAtLH(GLMPosition, GLMTarget, GLMUp);
        Projection = glm::perspectiveLH_NO(glm::radians(FoV), Aspect, Near, Far);
    }

    return BLOCK_SUCCESS_TRUE;
}

