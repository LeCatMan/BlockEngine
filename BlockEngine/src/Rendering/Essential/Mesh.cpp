#include "Mesh.hpp"

#include "../RenderingEngine/RenderingEngine.hpp"
#include "../Shader/Shader.hpp"
#include "Essential.hpp"
#include "../../../external/glm/glm/glm.hpp"
#include "../../../external/glm/glm/gtc/matrix_transform.hpp"
#include "../../../external/glm/glm/gtc/type_ptr.hpp"


BlockResult Mesh::LoadMesh(const char *VertexShaderPath, const char *FragmentShaderPath, const float *Vertices, size_t VerticesSize, const unsigned int *MeshIndices, size_t MeshIndicesSize, size_t MeshIndicesArraySize, bool PerVertexColor, bool texture, const char *ImagePath, BlockTextureFlags MinifyFilter, BlockTextureFlags MagnifyingFilter, BlockTextureFlags TextureBorder, Color TextureBorderColor, Color color, Blockwindow **Window, int WindowCount, std::vector<TextureMeshData> TextureMeshDataList)
{
    if (RenderingInitialized)
    {
        if (IsLoaded)
        {
            warning("Cannot load mesh because it's already loaded");
            return BLOCK_FAILURE;
        }
        else
        {
            if (WindowCount <= 0)
            {
                error("Invalid parameter WindowCount value should be over 0");
                return BLOCK_ERR_INVALID_PARAM;
            }
            else
            {
                count = WindowCount;
                WindowTargets.resize(WindowCount);
                SizeOfMeshIndices = MeshIndicesSize / MeshIndicesArraySize;
                TextureDataList.resize(TextureMeshDataList);
                TextureDataList = TextureMeshDataList;

                for (int i = 0; i < WindowCount; i++)
                {
                    if (Window[i] == nullptr)
                    {
                        error("Invalid window parameter");
                        return BLOCK_ERR_INVALID_PARAM;
                    }
                    else
                    {
                        WindowTargets[i].Window = Window[i];
                        glfwMakeContextCurrent(WindowTargets[i].Window);

                        Shader2D Shader;
                        if (Shader.CreateShader2D(VertexShaderPath, FragmentShaderPath) < 0)
                        {
                            error("Shader creation failed");
                            return BLOCK_FAILURE;
                        }
                        else
                        {
                            CreateVAO(&WindowTargets[i].VAO);
                            CreateVBO(Vertices, VerticesSize, &WindowTargets[i].VBO, PerVertexColor, texture, true);
                            CreateEBO(MeshIndices, MeshIndicesSize, &WindowTargets[i].EBO);
                            ShaderProgram(&WindowTargets[i].ID, Shader.VertexShaderID, Shader.FragmentShaderID);

                            glUseProgram(WindowTargets[i].ID);
                            glUniform4f(glGetUniformLocation(WindowTargets[i].ID, "color"), color.r, color.g, color.b, color.a);
                        }
                    }
                }
                
                IsLoaded = true;
                return BLOCK_SUCCESS_TRUE;
            }
        }
    }
    else
    {
        error("Cannot load mesh because the Rendering engine isn't Initialized");
        return BLOCK_FAILURE;
    }
}


BlockResult Mesh::LoadEmbeddedMesh(const char *VertexShaderSource, const char *FragmentShaderSource, const float *Vertices, size_t VerticesSize, const unsigned int *MeshIndices, size_t MeshIndicesSize, size_t MeshIndicesArraySize, bool PerVertexColor, bool texture, const char *ImagePath, BlockTextureFlags MinifyFilter, BlockTextureFlags MagnifyingFilter, BlockTextureFlags TextureBorder, Color TextureBorderColor, Color color, Blockwindow **Window, int WindowCount)
{
    if (RenderingInitialized)
    {
        if (IsLoaded)
        {
            warning("Cannot load mesh because it's already loaded");
            return BLOCK_FAILURE;
        }
        else
        {
            if (WindowCount <= 0)
            {
                error("Invalid parameter WindowCount value should be over 0");
                return BLOCK_ERR_INVALID_PARAM;
            }
            else
            {
                count = WindowCount;
                WindowTargets.resize(WindowCount);
                SizeOfMeshIndices = MeshIndicesSize / MeshIndicesArraySize;

                for (int i = 0; i < WindowCount; i++)
                {
                    if (Window[i] == nullptr)
                    {
                        error("Invalid window parameter");
                        return BLOCK_ERR_INVALID_PARAM;
                    }
                    else
                    {
                        WindowTargets[i].Window = Window[i];
                        glfwMakeContextCurrent(WindowTargets[i].Window);

                        Shader2D Shader;
                        if (Shader.CreateEmbeddedShader2D(VertexShaderSource, FragmentShaderSource) < 0)
                        {
                            error("Shader creation failed");
                            return BLOCK_FAILURE;
                        }
                        else
                        {
                            CreateVAO(&WindowTargets[i].VAO);
                            CreateVBO(Vertices, VerticesSize, &WindowTargets[i].VBO, PerVertexColor, texture, true);
                            CreateEBO(MeshIndices, MeshIndicesSize, &WindowTargets[i].EBO);
                            ShaderProgram(&WindowTargets[i].ID, Shader.VertexShaderID, Shader.FragmentShaderID);

                            glUseProgram(WindowTargets[i].ID);
                            glUniform4f(glGetUniformLocation(WindowTargets[i].ID, "color"), color.r, color.g, color.b, color.a);
                        }
                    }
                }
                
                IsLoaded = true;
                return BLOCK_SUCCESS_TRUE;
            }
        }
    }
    else
    {
        error("Cannot load mesh because the Rendering engine isn't Initialized");
        return BLOCK_FAILURE;
    }
}


void Mesh::DrawMesh(int WindowNumber, bool texture, BlockCamera Camera, bool WireMode, Color color, FloatVector3 Position, FloatVector3 Rotation, FloatVector3 Scale)
{
    glm::mat4 Transform = glm::mat4(1.0f);

    Transform = glm::translate(Transform, glm::vec3(Position.x, Position.y, Position.z));

    Transform = glm::rotate(Transform, glm::radians(Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    Transform = glm::rotate(Transform, glm::radians(Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    Transform = glm::rotate(Transform, glm::radians(Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

    Transform = glm::scale(Transform, glm::vec3(Scale.x, Scale.y, Scale.z));

    if (WindowNumber <= count && WindowNumber >= 1)
    {
        glEnable(GL_CULL_FACE);
        glfwMakeContextCurrent(WindowTargets[WindowNumber - 1].Window);
        glUseProgram(WindowTargets[WindowNumber - 1].ID);
        if(texture){
            glActiveTexture(GL_TEXTURE0);
            glUniform1i(glGetUniformLocation(Windows[WindowNumber - 1].TextureShader, "Texture"), 0);
        }
        glUniformMatrix4fv(glGetUniformLocation(WindowTargets[WindowNumber - 1].ID, "Transform"), 1, GL_FALSE, glm::value_ptr(Transform));
        glUniformMatrix4fv(glGetUniformLocation(WindowTargets[WindowNumber - 1].ID, "View"), 1, GL_FALSE, glm::value_ptr(Camera.GetView()));
        glUniformMatrix4fv(glGetUniformLocation(WindowTargets[WindowNumber - 1].ID, "Projection"), 1, GL_FALSE, glm::value_ptr(Camera.GetProjection()));
        if(texture){glBindTexture(GL_TEXTURE_2D, TextureID);}
        glUniform4f(glGetUniformLocation(WindowTargets[WindowNumber - 1].ID, "color"), color.r, color.g, color.b, color.a);
        glBindVertexArray(WindowTargets[WindowNumber - 1].VAO);
        glPolygonMode(GL_FRONT_AND_BACK, WireMode ? GL_LINE : GL_FILL);
        glDrawElements(GL_TRIANGLES, SizeOfMeshIndices, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
    else
    {
        error("Invalid parameter WindowNumber out of bounds");
    }
}


BlockResult Mesh::UnloadMesh()
{
    if (RenderingInitialized)
    {
        if (IsLoaded)
        {
            for (int i = 0; i < count; i++)
            {
                glfwMakeContextCurrent(WindowTargets[i].Window);
                DestroyShader(WindowTargets[i].ID);
                DestroyVAO(WindowTargets[i].VAO);
                DestroyVBO(WindowTargets[i].VBO);
                DestroyEBO(WindowTargets[i].EBO);

                WindowTargets[i].ID = 0;
                WindowTargets[i].VAO = 0;
                WindowTargets[i].VBO = 0;
                WindowTargets[i].EBO = 0;
            }
            WindowTargets.clear();
            WindowTargets.shrink_to_fit();
            count = 0;
            IsLoaded = false;
            rendering("Destroyed the Mesh's resources");
            return BLOCK_SUCCESS_TRUE;
        }
        else
        {
            warning("Cannot unload Mesh because it's already unload");
            return BLOCK_FAILURE;
        }
    }
    else
    {
        error("Cannot unload Mesh because the Rendering engine isn't Initialized");
        return BLOCK_FAILURE;
    }
}

