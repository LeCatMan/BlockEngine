#include "Shader.hpp"


#include "../Essential/Essential.hpp"
#include <string.h>


BlockResult Shader2D::CreateShader2D(const char *VertexShaderSourcePath, const char *FragmentShaderSourcePath)
{
    #pragma region Vertex Shader

    char *VertexSource = GetFileText(VertexShaderSourcePath);

    if(!VertexSource)
    {
        error("Invalid Path (VertexShaderSourcePath)");
        return BLOCK_ERR_INVALID_PARAM;
    }

    vertexshadersource = new char[strlen(VertexSource) + 1];
    strcpy(vertexshadersource, VertexSource);

    free(VertexSource);
    VertexSource = nullptr;

    if(!vertexshadersource)
    {
        error("Invalid Path (VertexShaderSourcePath)");
        return BLOCK_ERR_INVALID_PARAM;
    }

    VertexShaderID = glCreateShader(GL_VERTEX_SHADER);            // creating the vertex shader.
    glShaderSource(VertexShaderID, 1, &vertexshadersource, NULL); // addes the source to the shader.
    glCompileShader(VertexShaderID);
    delete[] vertexshadersource;
    vertexshadersource = nullptr;

    int success;
    char infoLog[512];

    glGetShaderiv(VertexShaderID, GL_COMPILE_STATUS, &success); // checks if the shader compiled successfully.

    if (!success)
    {
        glGetShaderInfoLog(VertexShaderID, 512, NULL, infoLog);
        error("Vertex shader compilation failed: %s", infoLog);
        return BLOCK_FAILURE;
    }

    #pragma endregion

    #pragma region Fragment Shader

    char *FragmentSource = GetFileText(FragmentShaderSourcePath);

    if(!FragmentSource)
    {
        error("Invalid Path (FragmentShaderSourcePath)");
        return BLOCK_ERR_INVALID_PARAM;
    }

    fragmentshadersource = new char[strlen(FragmentSource) + 1];
    strcpy(fragmentshadersource, FragmentSource);

    free(FragmentSource);
    FragmentSource = nullptr;

    if(!fragmentshadersource)
    {
        error("Invalid Path (FragmentShaderSourcePath)");
        return BLOCK_ERR_INVALID_PARAM;
    }

    FragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FragmentShaderID, 1, &fragmentshadersource, NULL);
    glCompileShader(FragmentShaderID);
    delete[] fragmentshadersource;
    fragmentshadersource = nullptr;

    glGetShaderiv(FragmentShaderID, GL_COMPILE_STATUS, &success); // checks if the shader compiled successfully.
    
    if (!success)
    {
        glGetShaderInfoLog(FragmentShaderID, 512, NULL, infoLog);
        error("Fragment shader compilation failed: %s", infoLog);
        return BLOCK_FAILURE;
    }

    #pragma endregion

    if (ShaderProgram(&ShaderID, VertexShaderID, FragmentShaderID) < 0)
    {
        error("Failed to create shader program");
        return BLOCK_FAILURE;
    }
    VertexShaderID = 0;
    FragmentShaderID = 0;

    return BLOCK_SUCCESS_TRUE;
}


BlockResult Shader2D::CreateEmbeddedShader2D(const char *VertexShaderSource, const char *FragmentShaderSource)
{
    #pragma region Vertex Shader

    if (!VertexShaderSource)
    {
        error("Invalid Source (VertexShaderSource)");
        return BLOCK_ERR_INVALID_PARAM;
    }

    vertexshadersource = new (std::nothrow) char[strlen(VertexShaderSource) + 1];
    if (!vertexshadersource)
    {
        error("Bad memory alloc (VertexShaderSource)");
        return BLOCK_ERR_INIT_FAILED;
    }
    strcpy(vertexshadersource, VertexShaderSource);

    VertexShaderID = glCreateShader(GL_VERTEX_SHADER);            // creating the vertex shader.
    glShaderSource(VertexShaderID, 1, &vertexshadersource, NULL); // addes the source to the shader.
    glCompileShader(VertexShaderID);
    delete[] vertexshadersource;
    vertexshadersource = nullptr;

    int success;
    char infoLog[512];

    glGetShaderiv(VertexShaderID, GL_COMPILE_STATUS, &success); // checks if the shader compiled successfully.

    if (!success)
    {
        glGetShaderInfoLog(VertexShaderID, 512, NULL, infoLog);
        error("Vertex shader compilation failed: %s", infoLog);
        return BLOCK_FAILURE;
    }

    #pragma endregion

    #pragma region Fragment Shader

    if (!FragmentShaderSource)
    {
        error("Invalid Source (FragmentShaderSource)");
        return BLOCK_ERR_INVALID_PARAM;
    }

    fragmentshadersource = new (std::nothrow) char[strlen(FragmentShaderSource) + 1];
    if (!fragmentshadersource)
    {
        error("Bad memory alloc (FragmentShaderSource)");
        return BLOCK_ERR_INIT_FAILED;
    }
    strcpy(fragmentshadersource, FragmentShaderSource);

    FragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FragmentShaderID, 1, &fragmentshadersource, NULL);
    glCompileShader(FragmentShaderID);
    delete[] fragmentshadersource;
    fragmentshadersource = nullptr;

    glGetShaderiv(FragmentShaderID, GL_COMPILE_STATUS, &success); // checks if the shader compiled successfully.

    if (!success)
    {
        glGetShaderInfoLog(FragmentShaderID, 512, NULL, infoLog);
        error("Fragment shader compilation failed: %s", infoLog);
        return BLOCK_FAILURE;
    }

    #pragma endregion

    if (ShaderProgram(&ShaderID, VertexShaderID, FragmentShaderID) < 0)
    {
        error("Failed to create shader program");
        return BLOCK_FAILURE;
    }
    VertexShaderID = 0;
    FragmentShaderID = 0;

    return BLOCK_SUCCESS_TRUE;
}


Shader2D::~Shader2D(){}

