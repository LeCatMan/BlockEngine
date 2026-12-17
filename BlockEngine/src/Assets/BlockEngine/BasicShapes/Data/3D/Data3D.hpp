#pragma once


/** 
 * Basic 3D shapes provided by Block Engine.
 * 
 * Every cube variant has 24 vertices (4 per face), so one index
 * array works for all of them and each face can have its own
 * color and UV coordinates.
 * 
 * Faces are listed in this order: -X, +X, -Y, +Y, +Z, -Z
 * (X forward, Y right, Z up).
**/


// =========================
// |         Cube          |
// =========================


extern const float CubeVertices[72];
extern const float CubeVerticesUV[120];
extern const float CubeVerticesColor[168];
extern const float CubeVerticesColorUV[216];
extern const unsigned int CubeIndices[36];