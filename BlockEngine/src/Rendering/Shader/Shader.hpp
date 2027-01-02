#pragma once

#include <string>
#include "../../../external/glad/include/glad/glad.h"
#include "../../Helpers/Utilities/BlockResult.hpp"

class Shape2D;

/**
 * Shader2D
 * --------
 * Handles shader creation and management for 2D rendering.
 *
 * Example:
 *     Shader2D MyShader("vertex.vert", "fragment.frag");
 */
class Shader2D
{
private:
    char *vertexshadersource = nullptr;
    char *fragmentshadersource = nullptr;
public:

    unsigned int VertexShaderID = 0;
    unsigned int FragmentShaderID = 0;
    unsigned int ShaderID = 0;

    BlockResult CreateShader2D(const char *VertexShaderSourcePath, const char *FragmentShaderSourcePath);

    BlockResult CreateEmbeddedShader2D(const char *VertexShaderSource, const char *FragmentShaderSource);

    void SetBool(const std::string &AddressName, bool value) const
    {         
        glUniform1i(glGetUniformLocation(ShaderID, AddressName.c_str()), (int)value); 
    }
    void SetInt(const std::string &AddressName, int value) const
    { 
        glUniform1i(glGetUniformLocation(ShaderID, AddressName.c_str()), value); 
    }
    void SetFloat(const std::string &AddressName, float value) const
    { 
        glUniform1f(glGetUniformLocation(ShaderID, AddressName.c_str()), value); 
    } 

    ~Shader2D();

    Shader2D() = default;
    Shader2D(const Shader2D&) = delete;
    Shader2D& operator=(const Shader2D&) = delete;
    Shader2D(Shader2D&&) = delete;
    Shader2D& operator=(Shader2D&&) = delete;
};

