#pragma once

#include "../../Helpers/Utilities/BlockResult.hpp"
#include "../../Helpers/Math/MathUtilities/MathUtilities.hpp"
#include "../../../external/glm/glm/glm.hpp"

class BlockCamera
{
private:
    FloatVector3 Position   = { 0.0f, 0.0f, 0.0f};
    FloatVector3 Target     = { 1.0f, 0.0f, 0.0f};
    FloatVector3 Forward    = { 1.0f, 0.0f, 0.0f};
    FloatVector3 Direction  = {-1.0f, 0.0f, 0.0f};
    FloatVector3 Right      = { 0.0f, 1.0f, 0.0f};
    FloatVector3 Up         = { 0.0f, 0.0f, 1.0f};
    glm::mat4    View       = glm::mat4(1.0f);
    glm::mat4    Projection = glm::mat4(1.0f);
public:
    float        Height,Width = 0;
    float        FoV          = 90.0f;
    float        Near         = 0.1f;
    float        Far          = 1000.0f;
    BlockResult         Create(int WindowWidth, int WindowHeight, FloatVector3 CameraPosition, FloatVector3 CameraTarget, FloatVector3 Rotation, float NearPlane, float FarPlane, bool LookAtTarget, bool Orthographic);
    BlockResult         Update(int WindowWidth, int WindowHeight, FloatVector3 CameraPosition, FloatVector3 CameraTarget, FloatVector3 Rotation, float NearPlane, float FarPlane, bool LookAtTarget, bool Orthographic);
    const glm::mat4&    GetView()       const { return View;      }
    const glm::mat4&    GetProjection() const { return Projection;}
    const FloatVector3& GetForward()    const { return Forward;   }
    const FloatVector3& GetRight()      const { return Right;     }
    const FloatVector3& GetPosition()   const { return Position;  }
    const FloatVector3& GetTarget()     const { return Target;    }
    const FloatVector3& GetDirection()  const { return Direction; }
    const FloatVector3& GetUp()         const { return Up;        }
};

