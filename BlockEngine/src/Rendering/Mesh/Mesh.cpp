#include "Mesh.hpp"

#include "../RenderingEngine/RenderingEngine.hpp"
#include "../Shader/Shader.hpp"
#include "../../../external/glm/glm/glm.hpp"
#include "../../../external/glm/glm/gtc/matrix_transform.hpp"
#include "../../../external/glm/glm/gtc/type_ptr.hpp"
#define STB_IMAGE_IMPLEMENTATION   // remove this line if another .cpp already defines it (duplicate symbols)
#include "../../../external/stb-master/stb_image.h"
#include <string>
#include <cstddef>

/**
 * Loads every texture in the list into GL textures.
 * Uses whichever GL context is current, so call it after a window exists.
 *
 * @return BLOCK_SUCCESS_TRUE when done (already-loaded or invalid entries are skipped with a log),
 *         BLOCK_ERR_INIT_FAILED if an image can't be read,
 *         BLOCK_FAILURE if the rendering engine isn't initialized.
 */
BlockResult Mesh::LoadTexture(std::vector<TextureData> MeshTextureDataList)
{
    if (!RenderingInitialized)
    {
        error("Cannot load Texture because the Rendering engine isn't Initialized");
        return BLOCK_FAILURE;
    }

    TextureDataList = MeshTextureDataList;
    TextureArraySize = (int)TextureDataList.size();

    stbi_set_flip_vertically_on_load(true);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for (int i = 0; i < TextureArraySize; i++)
    {
        TextureData &tex = TextureDataList[i];

        if (tex.IsTextureLoaded)
        {
            warning("The texture is already loaded!");
            continue;
        }

        int width, height, nrChannels;
        unsigned char *data = nullptr;
        int wantedChannels = tex.RGBA ? 4 : 3;

        if (tex.Embedded)
        {
            if (tex.ImageSize == 0)
            {
                error("Invalid Parameter ImageSize cannot be 0 for an embedded texture!");
                continue;
            }
            data = stbi_load_from_memory((const stbi_uc *)tex.Image, (int)tex.ImageSize, &width, &height, &nrChannels, wantedChannels);
        }
        else
        {
            data = stbi_load(tex.Image, &width, &height, &nrChannels, wantedChannels);
        }

        if (!data)
        {
            error("Failed to Load texture!");
            error("STBI reason: %s", stbi_failure_reason());
            return BLOCK_ERR_INIT_FAILED;
        }

        GLenum format = tex.RGBA ? GL_RGBA : GL_RGB;

        glGenTextures(1, &tex.ID);
        glBindTexture(GL_TEXTURE_2D, tex.ID);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, tex.MinifyFilter);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, tex.MagnifyingFilter);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(data);
        tex.IsTextureLoaded = true;
    }

    return BLOCK_SUCCESS_TRUE;
}


BlockResult Mesh::LoadMesh(const char *VertexShader, const char *FragmentShader, const float *MeshVertices, size_t MeshSize, const unsigned int *MeshIndices, size_t MeshIndicesSize, size_t MeshIndicesArraySize, bool PerVertexColor, bool texture, bool Embedded, BlockTextureFlags TextureBorder, Color TextureBorderColor, Color color, Blockwindow **Window, int WindowCount)
{
    if (!RenderingInitialized)
    {
        error("Cannot load mesh because the Rendering engine isn't Initialized");
        return BLOCK_FAILURE;
    }
    if (IsLoaded)
    {
        warning("Cannot load mesh because it's already loaded");
        return BLOCK_FAILURE;
    }
    if (WindowCount <= 0)
    {
        error("Invalid parameter WindowCount value should be over 0");
        return BLOCK_ERR_INVALID_PARAM;
    }

    WindowTargets.assign(WindowCount, WindowTarget());
    WindowSize = 0; // counts windows whose resources exist, so cleanup only touches those
    SizeOfMeshIndices = MeshIndicesSize / MeshIndicesArraySize;

    for (int i = 0; i < WindowCount; i++)
    {
        if (Window[i] == nullptr)
        {
            error("Invalid window parameter");
            IsLoaded = true; UnloadMesh();
            return BLOCK_ERR_INVALID_PARAM;
        }

        WindowTargets[i].Window = Window[i];
        WindowSize = i + 1;
        glfwMakeContextCurrent(WindowTargets[i].Window);

        Shader2D Shader;
        BlockResult shaderResult = Embedded ? Shader.CreateEmbeddedShader2D(VertexShader, FragmentShader)
                                            : Shader.CreateShader2D(VertexShader, FragmentShader);
        if (shaderResult < 0)
        {
            error("Shader creation failed");
            IsLoaded = true; UnloadMesh();
            return BLOCK_FAILURE;
        }

        CreateVAO(&WindowTargets[i].VAO);
        if (texture)
            CreateVBO(MeshVertices, MeshSize, &WindowTargets[i].VBO, PerVertexColor, true, true, TextureBorder, TextureBorderColor);
        else
            CreateVBO(MeshVertices, MeshSize, &WindowTargets[i].VBO, PerVertexColor, false, true);
        CreateEBO(MeshIndices, MeshIndicesSize, &WindowTargets[i].EBO);

        WindowTargets[i].ID = Shader.ShaderID;

        glUseProgram(WindowTargets[i].ID);
        glUniform4f(glGetUniformLocation(WindowTargets[i].ID, "color"), color.r, color.g, color.b, color.a); // the overlay color
    }

    IsLoaded = true;
    return BLOCK_SUCCESS_TRUE;
}


BlockResult Mesh::LoadMeshData(const MeshData &Data, const char *VertexShader, const char *FragmentShader, bool Embedded, Color color, Blockwindow **Window, int WindowCount)
{
    if (!RenderingInitialized)
    {
        error("Cannot load mesh because the Rendering engine isn't Initialized");
        return BLOCK_FAILURE;
    }
    if (IsLoaded)
    {
        warning("Cannot load mesh because it's already loaded");
        return BLOCK_FAILURE;
    }
    if (WindowCount <= 0 || Window == nullptr || Data.vertices.empty() || Data.indices.empty())
    {
        error("Invalid mesh data or WindowCount");
        return BLOCK_ERR_INVALID_PARAM;
    }

    // Textures are created in the first window's context.
    glfwMakeContextCurrent(Window[0]);
    if (!Data.Textures.empty())
    {
        BlockResult r = LoadTexture(Data.Textures);
        if (r < 0)
            return r;
    }

    WindowTargets.assign(WindowCount, WindowTarget());
    WindowSize = 0;
    SizeOfMeshIndices = Data.indices.size();

    for (int i = 0; i < WindowCount; i++)
    {
        if (Window[i] == nullptr)
        {
            error("Invalid window parameter");
            IsLoaded = true; UnloadMesh();
            return BLOCK_ERR_INVALID_PARAM;
        }

        WindowTargets[i].Window = Window[i];
        WindowSize = i + 1;
        glfwMakeContextCurrent(Window[i]);

        Shader2D Shader;
        BlockResult shaderResult = Embedded ? Shader.CreateEmbeddedShader2D(VertexShader, FragmentShader)
                                            : Shader.CreateShader2D(VertexShader, FragmentShader);
        if (shaderResult < 0)
        {
            error("Shader creation failed");
            IsLoaded = true; UnloadMesh();
            return BLOCK_FAILURE;
        }
        WindowTargets[i].ID = Shader.ShaderID;

        glGenVertexArrays(1, &WindowTargets[i].VAO);
        glGenBuffers(1, &WindowTargets[i].VBO);
        glGenBuffers(1, &WindowTargets[i].EBO);

        glBindVertexArray(WindowTargets[i].VAO);

        glBindBuffer(GL_ARRAY_BUFFER, WindowTargets[i].VBO);
        glBufferData(GL_ARRAY_BUFFER, Data.vertices.size() * sizeof(Vertex), Data.vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, WindowTargets[i].EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, Data.indices.size() * sizeof(unsigned int), Data.indices.data(), GL_STATIC_DRAW);

        // Layout: 0 position, 1 normal, 2 uv, 3 color
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, Position));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, Normal));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, UV));
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, color));

        glBindVertexArray(0);

        glUseProgram(WindowTargets[i].ID);
        glUniform4f(glGetUniformLocation(WindowTargets[i].ID, "color"), color.r, color.g, color.b, color.a);
    }

    IsLoaded = true;
    return BLOCK_SUCCESS_TRUE;
}


void Mesh::DrawMesh(int WindowNumber, bool texture, BlockCamera Camera, bool WireMode, Color color, FloatVector3 Position, FloatVector3 Rotation, FloatVector3 Scale)
{
    if (WindowNumber > WindowSize || WindowNumber < 1)
    {
        error("Invalid parameter WindowNumber out of bounds");
        return;
    }

    glm::mat4 Transform = glm::mat4(1.0f);
    Transform = glm::translate(Transform, glm::vec3(Position.x, Position.y, Position.z));
    Transform = glm::rotate(Transform, glm::radians(Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    Transform = glm::rotate(Transform, glm::radians(Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    Transform = glm::rotate(Transform, glm::radians(Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    Transform = glm::scale(Transform, glm::vec3(Scale.x, Scale.y, Scale.z));

    int windownumber = WindowNumber - 1;
    unsigned int program = WindowTargets[windownumber].ID;

    glEnable(GL_CULL_FACE);
    glfwMakeContextCurrent(WindowTargets[windownumber].Window);
    glUseProgram(program);
    glUniform1i(glGetUniformLocation(program, "HasTexture"), texture ? 1 : 0); // ignored by shaders without it

    if (texture)
    {
        unsigned int DiffuseNumber = 1;
        unsigned int SpecularNumber = 1;
        unsigned int NormalNumber = 1;

        for (int i = 0; i < TextureArraySize; i++)
        {
            std::string StringNumber;
            if (TextureDataList[i].Type == "texture_diffuse")
                StringNumber = std::to_string(DiffuseNumber++);
            else if (TextureDataList[i].Type == "texture_specular")
                StringNumber = std::to_string(SpecularNumber++);
            else if (TextureDataList[i].Type == "texture_normal")
                StringNumber = std::to_string(NormalNumber++);

            glActiveTexture(GL_TEXTURE0 + i);
            glUniform1i(glGetUniformLocation(program, ("material." + TextureDataList[i].Type + StringNumber).c_str()), i);
            glBindTexture(GL_TEXTURE_2D, TextureDataList[i].ID);
        }
        glActiveTexture(GL_TEXTURE0);
    }

    glUniformMatrix4fv(glGetUniformLocation(program, "Transform"), 1, GL_FALSE, glm::value_ptr(Transform));
    glUniformMatrix4fv(glGetUniformLocation(program, "View"), 1, GL_FALSE, glm::value_ptr(Camera.GetView()));
    glUniformMatrix4fv(glGetUniformLocation(program, "Projection"), 1, GL_FALSE, glm::value_ptr(Camera.GetProjection()));
    glUniform4f(glGetUniformLocation(program, "color"), color.r, color.g, color.b, color.a);

    glBindVertexArray(WindowTargets[windownumber].VAO);
    glPolygonMode(GL_FRONT_AND_BACK, WireMode ? GL_LINE : GL_FILL);
    glDrawElements(GL_TRIANGLES, (GLsizei)SizeOfMeshIndices, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}


BlockResult Mesh::UnloadMesh()
{
    if (!RenderingInitialized)
    {
        error("Cannot unload Mesh because the Rendering engine isn't Initialized");
        return BLOCK_FAILURE;
    }
    if (!IsLoaded)
    {
        warning("Cannot unload Mesh because it's already unload");
        return BLOCK_FAILURE;
    }

    // Per-window resources.
    for (int i = 0; i < WindowSize; i++)
    {
        if (WindowTargets[i].Window == nullptr)
            continue;

        glfwMakeContextCurrent(WindowTargets[i].Window);
        if (WindowTargets[i].ID != 0)
            glDeleteProgram(WindowTargets[i].ID);   // ID is a program, not a shader object
        DestroyVAO(WindowTargets[i].VAO);
        DestroyVBO(WindowTargets[i].VBO);
        DestroyEBO(WindowTargets[i].EBO);

        WindowTargets[i].ID = 0;
        WindowTargets[i].VAO = 0;
        WindowTargets[i].VBO = 0;
        WindowTargets[i].EBO = 0;
    }

    // Textures were created in the first window's context, so delete them there.
    if (WindowSize > 0 && WindowTargets[0].Window != nullptr)
        glfwMakeContextCurrent(WindowTargets[0].Window);

    for (int i = 0; i < TextureArraySize; i++)
    {
        if (TextureDataList[i].ID != 0)
            glDeleteTextures(1, &TextureDataList[i].ID);
        TextureDataList[i].ID = 0;
        TextureDataList[i].IsTextureLoaded = false;
        TextureDataList[i].Image = nullptr;
        TextureDataList[i].ImageSize = 0;
    }
    TextureDataList.clear();

    WindowTargets.clear();
    WindowTargets.shrink_to_fit();
    SizeOfMeshIndices = 0;
    WindowSize = 0;
    TextureArraySize = 0;
    IsLoaded = false;
    rendering("Destroyed the Mesh's resources");
    return BLOCK_SUCCESS_TRUE;
}