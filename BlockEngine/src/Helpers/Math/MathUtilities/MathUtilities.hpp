#pragma once
#include <stdarg.h>
#include <cmath>
#include "../../Logger/Logger.hpp"
#include "../../../../external/glm/glm/glm.hpp"

// ########################
// #        FLOAT         #
// ########################


typedef struct
{
    float x;
    float y;
    float width;
    float height;
} FloatRectangle;


typedef struct
{
    float x;
    float y;
} FloatVector2;


typedef struct
{
    float x;
    float y;
    float z;
} FloatVector3;


typedef struct
{
    float x;
    float y;
    float z;
    float w;
} FloatVector4;


// ########################
// #         INT          #
// ########################


typedef struct
{
    int x;
    int y;
    int width;
    int height;
} IntRectangle;


typedef struct
{
    int x;
    int y;
} IntVector2;


typedef struct
{
    int x;
    int y;
    int z;
} IntVector3;


typedef struct
{
    int x;
    int y;
    int z;
    int w;
} IntVector4;


// ########################
// #      2D HELPERS      #
// ########################


// Get the center of the screen.
static inline IntVector2 CenterOfScreen(IntVector2 Screen)
{
    return (IntVector2){
        Screen.x / 2,
        Screen.y / 2
    };
}


// Get half of an IntVector2.
static inline IntVector2 HalfIntVector2(IntVector2 Vector)
{
    return (IntVector2){
        Vector.x / 2,
        Vector.y / 2
    };
}


// Get half of a FloatVector2.
static inline FloatVector2 HalfFloatVector2(FloatVector2 Vector)
{
    return (FloatVector2){
        Vector.x / 2.0f,
        Vector.y / 2.0f
    };
}


static inline FloatVector2 NormalizeVector2(FloatVector2 Vector)
{
    float Length = sqrtf(Vector.x*Vector.x + Vector.y*Vector.y);

    if (Length < 0.0001f)
    {
        return {0.0f, 0.0f};
    }

    return {Vector.x / Length, Vector.y / Length};
}


static inline glm::vec2 ToGlmVector2(const FloatVector2 Vector)
{
    return glm::vec2(Vector.x, Vector.y);
}


static inline FloatVector2 FromGlmVector2(const glm::vec2 Vector)
{
    FloatVector2 Result;
    Result.x = Vector.x;
    Result.y = Vector.y;
    return Result;
}


// ########################
// #      3D HELPERS      #
// ########################


// Get half of an IntVector3.
static inline IntVector3 HalfIntVector3(IntVector3 Vector)
{
    return (IntVector3){
        Vector.x / 2,
        Vector.y / 2,
        Vector.z / 2
    };
}


// Get half of a FloatVector3.
static inline FloatVector3 HalfFloatVector3(FloatVector3 Vector)
{
    return (FloatVector3){
        Vector.x / 2.0f,
        Vector.y / 2.0f,
        Vector.z / 2.0f
    };
}


static inline FloatVector3 NormalizeVector3(FloatVector3 Vector)
{
    float Length = sqrtf(Vector.x*Vector.x + Vector.y*Vector.y + Vector.z*Vector.z);

    if (Length < 0.0001f)
    {
        return {0.0f, 0.0f, 0.0f};
    }

    return {Vector.x / Length, Vector.y / Length, Vector.z / Length};
}


static inline glm::vec3 ToGlmVector3(const FloatVector3 Vector)
{
    return glm::vec3(Vector.x, Vector.y, Vector.z);
}


static inline FloatVector3 FromGlmVector3(const glm::vec3 Vector)
{
    FloatVector3 Result;
    Result.x = Vector.x;
    Result.y = Vector.y;
    Result.z = Vector.z;
    return Result;
}


// ########################
// #      4D HELPERS      #
// ########################


// Get half of an IntVector4.
static inline IntVector4 HalfIntVector4(IntVector4 Vector)
{
    return (IntVector4){
        Vector.x / 2,
        Vector.y / 2,
        Vector.z / 2,
        Vector.w / 2
    };
}


// Get half of a FloatVector4.
static inline FloatVector4 HalfFloatVector4(FloatVector4 Vector)
{
    return (FloatVector4){
        Vector.x / 2.0f,
        Vector.y / 2.0f,
        Vector.z / 2.0f,
        Vector.w / 2.0f
    };
}


static inline FloatVector4 NormalizeVector4(FloatVector4 Vector)
{
    float Length = sqrtf(Vector.x*Vector.x + Vector.y*Vector.y + Vector.z*Vector.z + Vector.w*Vector.w);

    if (Length < 0.0001f)
    {
        return {0.0f, 0.0f, 0.0f, 0.0f};
    }

    return {Vector.x / Length, Vector.y / Length, Vector.z / Length, Vector.w / Length};
}


static inline glm::vec4 ToGlmVector4(const FloatVector4 Vector)
{
    return glm::vec4(Vector.x, Vector.y, Vector.z, Vector.w);
}


static inline FloatVector4 FromGlmVector4(const glm::vec4 Vector)
{
    FloatVector4 Result;
    Result.x = Vector.x;
    Result.y = Vector.y;
    Result.z = Vector.z;
    Result.w = Vector.w;
    return Result;
}


// ########################                                                                                                                                   
// #    NUMBER HELPERS    #
// ########################


// Get half of an integer.
static inline int HalfInt(int number)
{
    return number / 2;
}


// Get half of a float.
static inline float HalfFloat(float number)
{
    return number / 2.0f;
}


static inline float Normalize(float Number)
{
    float Length = sqrtf(Number*Number);

    if (Length < 0.0001f)
    {
        return 0.0f;
    }

    return {Number / Length};
}


// ########################
// #    OTHER HELPERS     #
// ########################


static inline double Sum(int count, ...)
{
    va_list args;
    va_start(args, count);

    double total = 0.0;

    for (int i = 0; i < count; ++i)
    {
        total += va_arg(args, double);
    }

    va_end(args);

    return total;
}


static inline FloatVector3 Cross(const FloatVector3& Vector1, const FloatVector3& Vector2)
{
    return {
        Vector1.y * Vector2.z - Vector1.z * Vector2.y,
        Vector1.z * Vector2.x - Vector1.x * Vector2.z,
        Vector1.x * Vector2.y - Vector1.y * Vector2.x
    };
}





