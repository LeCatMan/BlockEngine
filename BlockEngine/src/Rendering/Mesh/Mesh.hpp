#pragma once

#include <vector>
#include <string>
#include <cstddef>
#include "../../../external/glad/include/glad/glad.h"
#include "../../../external/glfw-3.5.1/include/GLFW/glfw3.h"
#include "../../../external/glm/glm/glm.hpp"
#include "../../Helpers/Math/MathUtilities/MathUtilities.hpp"
#include "../../Helpers/Utilities/BlockResult.hpp"
#include "../Color/Color.hpp"
#include "../Camera/Camera.hpp"
#include "../Essential/Essential.hpp"
#include "../../Assets/BlockEngine/GeneratedAssets/GeneratedAssets.hpp"
#include "../../Assets/BlockEngine/BasicShapes/BasicShapes.hpp"

using Blockwindow = GLFWwindow;


// Vertex layout uploaded by LoadMeshData (Color must be 4 floats: r, g, b, a).
struct Vertex
{
    FloatVector3 Position;
    Color        color;
    FloatVector2 UV;
    FloatVector3 Normal;
};

// the texture data
struct TextureData
{
    unsigned int ID = 0;
    bool IsTextureLoaded = false;

    // passed by the dev
    std::string Type;               // "texture_diffuse", "texture_specular", "texture_normal"
    bool Embedded = false;
    bool RGBA = true;
    const char *Image = nullptr;    // file path, or the image bytes when Embedded
    size_t ImageSize = 0;           // only used when Embedded: pass sizeof(ImageData)
    BlockTextureFlags MinifyFilter = BLOCK_LINEAR;
    BlockTextureFlags MagnifyingFilter = BLOCK_LINEAR;
};

struct MeshData
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<TextureData> Textures;
};

// the resource ids for each window
struct WindowTarget
{
    Blockwindow *Window = nullptr;
    unsigned int VAO = 0, VBO = 0, EBO = 0, ID = 0;   // ID is the shader program
};

class Mesh
{
private:
    size_t SizeOfMeshIndices = 0;
    bool IsLoaded = false;
    int WindowSize = 0;
    int TextureArraySize = 0;

public:
    std::vector<WindowTarget> WindowTargets;
    std::vector<TextureData> TextureDataList;

    BlockResult LoadTexture(std::vector<TextureData> MeshTextureDataList);

    // Raw float arrays (for the built-in shapes).
    BlockResult LoadMesh(const char *VertexShader, const char *FragmentShader, const float *MeshVertices, size_t MeshSize, const unsigned int *MeshIndices, size_t MeshIndicesSize, size_t MeshIndicesArraySize, bool PerVertexColor, bool texture, bool Embedded, BlockTextureFlags TextureBorder, Color TextureBorderColor, Color color, Blockwindow **Window, int WindowCount);

    // Vertex/index vectors (for loaded models).
    BlockResult LoadMeshData(const MeshData &Data, const char *VertexShader, const char *FragmentShader, bool Embedded, Color color, Blockwindow **Window, int WindowCount);

    void DrawMesh(int WindowNumber, bool texture, BlockCamera Camera, bool WireMode, Color color, FloatVector3 Position, FloatVector3 Rotation, FloatVector3 Scale);

    BlockResult UnloadMesh();

    bool HasTextures() const { return TextureArraySize > 0; }

    Mesh() = default;
    ~Mesh() { if (IsLoaded) UnloadMesh(); }
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
};


class Triangle : public Mesh
{
public:
    using Mesh::LoadTexture;

    BlockResult LoadTriangle(bool PerVertexColor, bool texture, BlockTextureFlags TextureBorder, Color TextureBorderColor, Color color, Blockwindow **Window, int WindowCount)
    {
        return LoadMesh(texture ? asset_BasicVertexTextureShader_vert : PerVertexColor ? asset_BasicPerVertexVertexShader_vert : asset_BasicVertexShader_vert,
            texture ? asset_BasicFragmentTextureShader_frag : PerVertexColor ? asset_BasicPerVertexFragmentShader_frag : asset_BasicFragmentShader_frag,
            texture ? TriangleVerticesColorUV : PerVertexColor ? TriangleVerticesColor : TriangleVertices,
            texture ? sizeof(TriangleVerticesColorUV) : PerVertexColor ? sizeof(TriangleVerticesColor) : sizeof(TriangleVertices),
            TriangleIndices, sizeof(TriangleIndices), sizeof(TriangleIndices[0]),
            PerVertexColor, texture, true, TextureBorder, TextureBorderColor, color, Window, WindowCount);
    }

    void DrawTriangle(int WindowNumber, bool texture, BlockCamera Camera, bool WireMode, Color color, FloatVector3 Position, FloatVector3 Rotation, FloatVector3 Scale)
    {
        DrawMesh(WindowNumber, texture, Camera, WireMode, color, Position, Rotation, Scale);
    }

    BlockResult UnloadSquare() { return UnloadMesh(); }

private:
    using Mesh::LoadMeshData;
    using Mesh::LoadMesh;
    using Mesh::DrawMesh;
};


class Square : public Mesh
{
public:
    using Mesh::LoadTexture;

    BlockResult LoadSquare(bool PerVertexColor, bool texture, BlockTextureFlags TextureBorder, Color TextureBorderColor, Color color, Blockwindow **Window, int WindowCount)
    {
        return LoadMesh(texture ? asset_BasicVertexTextureShader_vert : PerVertexColor ? asset_BasicPerVertexVertexShader_vert : asset_BasicVertexShader_vert,
            texture ? asset_BasicFragmentTextureShader_frag : PerVertexColor ? asset_BasicPerVertexFragmentShader_frag : asset_BasicFragmentShader_frag,
            texture ? SquareVerticesColorUV : PerVertexColor ? SquareVerticesColor : SquareVertices,
            texture ? sizeof(SquareVerticesColorUV) : PerVertexColor ? sizeof(SquareVerticesColor) : sizeof(SquareVertices),
            SquareIndices, sizeof(SquareIndices), sizeof(SquareIndices[0]),
            PerVertexColor, texture, true, TextureBorder, TextureBorderColor, color, Window, WindowCount);
    }

    void DrawSquare(int WindowNumber, bool texture, BlockCamera Camera, bool WireMode, Color color, FloatVector3 Position, FloatVector3 Rotation, FloatVector3 Scale)
    {
        DrawMesh(WindowNumber, texture, Camera, WireMode, color, Position, Rotation, Scale);
    }

    BlockResult UnloadSquare() { return UnloadMesh(); }

private:
    using Mesh::LoadMeshData;
    using Mesh::LoadMesh;
    using Mesh::DrawMesh;
};