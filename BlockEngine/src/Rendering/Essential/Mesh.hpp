#pragma once

#include <vector>
#include <string>
#include "../../../external/glm/glm/glm.hpp"
#include "../../Helpers/Math/MathUtilities/MathUtilities.hpp"
#include "../Color/Color.hpp"



struct Vertex
{
    FloatVector3 Position;
    Color        color;
    FloatVector3 UV;
    FloatVector3 Normal;
};

struct MeshData
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> Textures;
};

struct TextureMeshData
{
    unsigned int ID;
    std::string Type;
};  

struct WindowTarget
{
    Blockwindow *Window = nullptr;
    unsigned int VAO = 0, VBO = 0, EBO = 0, ID = 0;
};

class Mesh
{
    private:

    size_t SizeOfMeshIndices = 0;
    bool IsMeshLoaded = false;
    bool IsLoaded = false;
    int count = 0;
    public:
        std::vector<WindowTarget> WindowTargets;
        std::vector<TextureMeshData> TextureDataList;

        BlockResult LoadMesh(const char *VertexShaderPath, const char *FragmentShaderPath, const float *Vertices, size_t VerticesSize, const unsigned int *MeshIndices, size_t MeshIndicesSize, size_t MeshIndicesArraySize, bool PerVertexColor, bool texture, const char *ImagePath, BlockTextureFlags MinifyFilter, BlockTextureFlags MagnifyingFilter, BlockTextureFlags TextureBorder, Color TextureBorderColor, Color color, Blockwindow **Window, int WindowCount);
        
        BlockResult LoadEmbeddedMesh(const char *VertexShaderSource, const char *FragmentShaderSource, const float *Vertices, size_t VerticesSize, const unsigned int *MeshIndices, size_t MeshIndicesSize, size_t MeshIndicesArraySize, bool PerVertexColor, bool texture, const char *ImagePath, BlockTextureFlags MinifyFilter, BlockTextureFlags MagnifyingFilter, BlockTextureFlags TextureBorder, Color TextureBorderColor, Color color, Blockwindow **Window, int WindowCount);

        void DrawMesh(int WindowNumber, BlockCamera Camera, bool WireMode, Color color, FloatVector3 Position, FloatVector3 Rotation, FloatVector3 Scale);

        BlockResult UnloadMesh();
};  
