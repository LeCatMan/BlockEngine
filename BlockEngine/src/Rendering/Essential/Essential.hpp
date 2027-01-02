#pragma once

#include "../Color/Color.hpp"

#include "../../../external/glad/include/glad/glad.h"

/* Texture flags. */
typedef enum BlockTextureFlags
{
    // The default behavior for textures. Repeats the texture image.
    BLOCK_TEXTURE_REPEAT = GL_REPEAT,
    // Same as GL_REPEAT but mirrors the image with each repeat.
    BLOCK_TEXTURE_REPEAT_MIRRORED = GL_MIRRORED_REPEAT,
    // Clamps the coordinates between 0 and 1, stretching the edge pixels.
    BLOCK_TEXTURE_CLAMP_TO_EDGE = GL_CLAMP_TO_EDGE,
    // Coordinates outside the range use a user-specified border color.
    BLOCK_TEXTURE_CLAMP_TO_BORDER = GL_CLAMP_TO_BORDER,

    BLOCK_TEXTURE_MIN_FILTER = GL_TEXTURE_MIN_FILTER,
    BLOCK_TEXTURE_MAG_FILTER = GL_TEXTURE_MAG_FILTER,

    BLOCK_NEAREST = GL_NEAREST,
    BLOCK_LINEAR = GL_LINEAR
} BlockTextureFlags;

// ========================
// |         VAO          |
// ========================


BlockResult CreateVAO(unsigned int *VAO);


BlockResult DestroyVAO(unsigned int VAO);


// ========================
// |         VBO          |
// ========================


BlockResult CreateVBO(const float *Vertices, size_t VerticesSize, unsigned int *VBO, bool PerVertexColor, bool texture, bool RGBA, BlockTextureFlags TextureBorder = BLOCK_TEXTURE_REPEAT, Color TextureBorderColor = Color(255, 0, 255, 255));


BlockResult DestroyVBO(unsigned int VBO);


// ========================
// |         EBO          |
// ========================


BlockResult CreateEBO(const unsigned int *Indices, size_t Size, unsigned int *EBO);


BlockResult DestroyEBO(unsigned int EBO);


// ========================
// |    Shader Program    |
// ========================


BlockResult ShaderProgram(unsigned int *Shader, unsigned int VertexShader, unsigned int FragmentShader);

BlockResult DestroyShader(unsigned int Shader);

