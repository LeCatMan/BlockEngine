#include "Data3D.hpp"


/** 
 * Basic 3D shapes provided by Block Engine.
 * 
 * World: X = forward, Y = right, Z = up (left-handed).
 * 
 * Each face has 4 vertices in the same order as the 2D Square:
 * Bottom left, Bottom right, Top left, Top right,
 * as seen by someone looking at that face from OUTSIDE the cube.
 * The indices are the same pattern as SquareIndices for every face,
 * so each triangle is counter-clockwise when you look at it from outside.
 * 
 * If the cube looks inside-out in your scene, call glFrontFace(GL_CW) once.
**/


// =========================
// |         Cube          |
// =========================


// Position only
const float CubeVertices[72] = {
    //  x      y      z
    // Face -X
      -0.5f, -0.5f, -0.5f,   // Bottom left
      -0.5f,  0.5f, -0.5f,   // Bottom right
      -0.5f, -0.5f,  0.5f,   // Top left
      -0.5f,  0.5f,  0.5f,   // Top right

    // Face +X
       0.5f,  0.5f, -0.5f,   // Bottom left
       0.5f, -0.5f, -0.5f,   // Bottom right
       0.5f,  0.5f,  0.5f,   // Top left
       0.5f, -0.5f,  0.5f,   // Top right

    // Face -Y
       0.5f, -0.5f, -0.5f,   // Bottom left
      -0.5f, -0.5f, -0.5f,   // Bottom right
       0.5f, -0.5f,  0.5f,   // Top left
      -0.5f, -0.5f,  0.5f,   // Top right

    // Face +Y
      -0.5f,  0.5f, -0.5f,   // Bottom left
       0.5f,  0.5f, -0.5f,   // Bottom right
      -0.5f,  0.5f,  0.5f,   // Top left
       0.5f,  0.5f,  0.5f,   // Top right

    // Face +Z
      -0.5f, -0.5f,  0.5f,   // Bottom left
      -0.5f,  0.5f,  0.5f,   // Bottom right
       0.5f, -0.5f,  0.5f,   // Top left
       0.5f,  0.5f,  0.5f,   // Top right

    // Face -Z
      -0.5f, -0.5f, -0.5f,   // Bottom left
       0.5f, -0.5f, -0.5f,   // Bottom right
      -0.5f,  0.5f, -0.5f,   // Top left
       0.5f,  0.5f, -0.5f    // Top right
};


// Position + UV
const float CubeVerticesUV[120] = {
    // Position              // UV
    //  x      y      z       u      v
    // Face -X
      -0.5f, -0.5f, -0.5f,    0.0f, 0.0f,   // Bottom left
      -0.5f,  0.5f, -0.5f,    1.0f, 0.0f,   // Bottom right
      -0.5f, -0.5f,  0.5f,    0.0f, 1.0f,   // Top left
      -0.5f,  0.5f,  0.5f,    1.0f, 1.0f,   // Top right

    // Face +X
       0.5f,  0.5f, -0.5f,    0.0f, 0.0f,   // Bottom left
       0.5f, -0.5f, -0.5f,    1.0f, 0.0f,   // Bottom right
       0.5f,  0.5f,  0.5f,    0.0f, 1.0f,   // Top left
       0.5f, -0.5f,  0.5f,    1.0f, 1.0f,   // Top right

    // Face -Y
       0.5f, -0.5f, -0.5f,    0.0f, 0.0f,   // Bottom left
      -0.5f, -0.5f, -0.5f,    1.0f, 0.0f,   // Bottom right
       0.5f, -0.5f,  0.5f,    0.0f, 1.0f,   // Top left
      -0.5f, -0.5f,  0.5f,    1.0f, 1.0f,   // Top right

    // Face +Y
      -0.5f,  0.5f, -0.5f,    0.0f, 0.0f,   // Bottom left
       0.5f,  0.5f, -0.5f,    1.0f, 0.0f,   // Bottom right
      -0.5f,  0.5f,  0.5f,    0.0f, 1.0f,   // Top left
       0.5f,  0.5f,  0.5f,    1.0f, 1.0f,   // Top right

    // Face +Z
      -0.5f, -0.5f,  0.5f,    0.0f, 0.0f,   // Bottom left
      -0.5f,  0.5f,  0.5f,    1.0f, 0.0f,   // Bottom right
       0.5f, -0.5f,  0.5f,    0.0f, 1.0f,   // Top left
       0.5f,  0.5f,  0.5f,    1.0f, 1.0f,   // Top right

    // Face -Z
      -0.5f, -0.5f, -0.5f,    0.0f, 0.0f,   // Bottom left
       0.5f, -0.5f, -0.5f,    1.0f, 0.0f,   // Bottom right
      -0.5f,  0.5f, -0.5f,    0.0f, 1.0f,   // Top left
       0.5f,  0.5f, -0.5f,    1.0f, 1.0f    // Top right
};


// Position + Color (one color per face)
const float CubeVerticesColor[168] = {
    // Position              // Color
    //  x      y      z       r      g      b      a
    // Face -X (red)
      -0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f, 1.0f,   // Bottom left
      -0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  0.0f, 1.0f,   // Bottom right
      -0.5f, -0.5f,  0.5f,    1.0f,  0.0f,  0.0f, 1.0f,   // Top left
      -0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f, 1.0f,   // Top right

    // Face +X (green)
       0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f, 1.0f,   // Bottom left
       0.5f, -0.5f, -0.5f,    0.0f,  1.0f,  0.0f, 1.0f,   // Bottom right
       0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f, 1.0f,   // Top left
       0.5f, -0.5f,  0.5f,    0.0f,  1.0f,  0.0f, 1.0f,   // Top right

    // Face -Y (blue)
       0.5f, -0.5f, -0.5f,    0.0f,  0.0f,  1.0f, 1.0f,   // Bottom left
      -0.5f, -0.5f, -0.5f,    0.0f,  0.0f,  1.0f, 1.0f,   // Bottom right
       0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 1.0f,   // Top left
      -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 1.0f,   // Top right

    // Face +Y (yellow)
      -0.5f,  0.5f, -0.5f,    1.0f,  1.0f,  0.0f, 1.0f,   // Bottom left
       0.5f,  0.5f, -0.5f,    1.0f,  1.0f,  0.0f, 1.0f,   // Bottom right
      -0.5f,  0.5f,  0.5f,    1.0f,  1.0f,  0.0f, 1.0f,   // Top left
       0.5f,  0.5f,  0.5f,    1.0f,  1.0f,  0.0f, 1.0f,   // Top right

    // Face +Z (cyan)
      -0.5f, -0.5f,  0.5f,    0.0f,  1.0f,  1.0f, 1.0f,   // Bottom left
      -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  1.0f, 1.0f,   // Bottom right
       0.5f, -0.5f,  0.5f,    0.0f,  1.0f,  1.0f, 1.0f,   // Top left
       0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  1.0f, 1.0f,   // Top right

    // Face -Z (magenta)
      -0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  1.0f, 1.0f,   // Bottom left
       0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  1.0f, 1.0f,   // Bottom right
      -0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  1.0f, 1.0f,   // Top left
       0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  1.0f, 1.0f    // Top right
};


// Position + Color + UV (one color per face)
const float CubeVerticesColorUV[216] = {
    // Position              // Color              // UV
    //  x      y      z       r      g      b      a       u      v
    // Face -X (red)
      -0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,   // Bottom left
      -0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  0.0f, 1.0f,   1.0f, 0.0f,   // Bottom right
      -0.5f, -0.5f,  0.5f,    1.0f,  0.0f,  0.0f, 1.0f,   0.0f, 1.0f,   // Top left
      -0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,   // Top right

    // Face +X (green)
       0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f, 1.0f,   0.0f, 0.0f,   // Bottom left
       0.5f, -0.5f, -0.5f,    0.0f,  1.0f,  0.0f, 1.0f,   1.0f, 0.0f,   // Bottom right
       0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f, 1.0f,   0.0f, 1.0f,   // Top left
       0.5f, -0.5f,  0.5f,    0.0f,  1.0f,  0.0f, 1.0f,   1.0f, 1.0f,   // Top right

    // Face -Y (blue)
       0.5f, -0.5f, -0.5f,    0.0f,  0.0f,  1.0f, 1.0f,   0.0f, 0.0f,   // Bottom left
      -0.5f, -0.5f, -0.5f,    0.0f,  0.0f,  1.0f, 1.0f,   1.0f, 0.0f,   // Bottom right
       0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 1.0f,   0.0f, 1.0f,   // Top left
      -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 1.0f,   1.0f, 1.0f,   // Top right

    // Face +Y (yellow)
      -0.5f,  0.5f, -0.5f,    1.0f,  1.0f,  0.0f, 1.0f,   0.0f, 0.0f,   // Bottom left
       0.5f,  0.5f, -0.5f,    1.0f,  1.0f,  0.0f, 1.0f,   1.0f, 0.0f,   // Bottom right
      -0.5f,  0.5f,  0.5f,    1.0f,  1.0f,  0.0f, 1.0f,   0.0f, 1.0f,   // Top left
       0.5f,  0.5f,  0.5f,    1.0f,  1.0f,  0.0f, 1.0f,   1.0f, 1.0f,   // Top right

    // Face +Z (cyan)
      -0.5f, -0.5f,  0.5f,    0.0f,  1.0f,  1.0f, 1.0f,   0.0f, 0.0f,   // Bottom left
      -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  1.0f, 1.0f,   1.0f, 0.0f,   // Bottom right
       0.5f, -0.5f,  0.5f,    0.0f,  1.0f,  1.0f, 1.0f,   0.0f, 1.0f,   // Top left
       0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  1.0f, 1.0f,   1.0f, 1.0f,   // Top right

    // Face -Z (magenta)
      -0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  1.0f, 1.0f,   0.0f, 0.0f,   // Bottom left
       0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  1.0f, 1.0f,   1.0f, 0.0f,   // Bottom right
      -0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  1.0f, 1.0f,   0.0f, 1.0f,   // Top left
       0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  1.0f, 1.0f,   1.0f, 1.0f    // Top right
};


// Same pattern as SquareIndices, once per face
const unsigned int CubeIndices[36] = {
     0,  1,  2,    1,  3,  2,   // Face -X
     4,  5,  6,    5,  7,  6,   // Face +X
     8,  9, 10,    9, 11, 10,   // Face -Y
    12, 13, 14,   13, 15, 14,   // Face +Y
    16, 17, 18,   17, 19, 18,   // Face +Z
    20, 21, 22,   21, 23, 22    // Face -Z
};