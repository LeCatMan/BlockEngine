#include "Model.hpp"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <algorithm>
#include <deque>
#include "../Logger/Logger.hpp"

namespace
{
    struct ImportState
    {
        std::string Directory;
        std::deque<std::string> Paths;   // deque: pointers to elements stay valid as it grows
    };

    void LoadMaterialTextures(aiMaterial *Material, aiTextureType Type, const char *typeName, ImportState &state, std::vector<TextureData> &out)
    {
        for (unsigned int i = 0; i < Material->GetTextureCount(Type); i++)
        {
            aiString str;
            Material->GetTexture(Type, i, &str);

            std::string relative = str.C_Str();
            if (!relative.empty() && relative[0] == '*')
            {
                warning("Skipping a texture that's embedded in the model file");
                continue;
            }
            std::replace(relative.begin(), relative.end(), '\\', '/');

            state.Paths.push_back(state.Directory + "/" + relative);

            TextureData tex;
            tex.Type = typeName;
            tex.Image = state.Paths.back().c_str();
            out.push_back(tex);
        }
    }

    MeshData ProcessMesh(aiMesh *mesh, const aiScene *scene, ImportState &state)
    {
        MeshData data;
        data.vertices.reserve(mesh->mNumVertices);

        for (unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
            Vertex v;
            v.Position.x = mesh->mVertices[i].x;
            v.Position.y = mesh->mVertices[i].y;
            v.Position.z = mesh->mVertices[i].z;

            if (mesh->HasNormals())
            {
                v.Normal.x = mesh->mNormals[i].x;
                v.Normal.y = mesh->mNormals[i].y;
                v.Normal.z = mesh->mNormals[i].z;
            }
            else { v.Normal.x = 0.0f; v.Normal.y = 0.0f; v.Normal.z = 0.0f; }

            if (mesh->mTextureCoords[0])
            {
                v.UV.x = mesh->mTextureCoords[0][i].x;
                v.UV.y = mesh->mTextureCoords[0][i].y;
            }
            else { v.UV.x = 0.0f; v.UV.y = 0.0f; }

            if (mesh->HasVertexColors(0))
            {
                v.color.r = mesh->mColors[0][i].r;
                v.color.g = mesh->mColors[0][i].g;
                v.color.b = mesh->mColors[0][i].b;
                v.color.a = mesh->mColors[0][i].a;
            }
            else { v.color.r = 1.0f; v.color.g = 1.0f; v.color.b = 1.0f; v.color.a = 1.0f; }

            data.vertices.push_back(v);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++)
        {
            const aiFace &face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                data.indices.push_back(face.mIndices[j]);
        }

        if (mesh->mMaterialIndex < scene->mNumMaterials)
        {
            aiMaterial *material = scene->mMaterials[mesh->mMaterialIndex];
            LoadMaterialTextures(material, aiTextureType_DIFFUSE,  "texture_diffuse",  state, data.Textures);
            LoadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular", state, data.Textures);
            LoadMaterialTextures(material, aiTextureType_HEIGHT,   "texture_normal",   state, data.Textures); // .obj stores normal maps as HEIGHT
        }
        return data;
    }

    void ProcessNode(aiNode *node, const aiScene *scene, ImportState &state, std::vector<MeshData> &out)
    {
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
            out.push_back(ProcessMesh(scene->mMeshes[node->mMeshes[i]], scene, state));

        for (unsigned int i = 0; i < node->mNumChildren; i++)
            ProcessNode(node->mChildren[i], scene, state, out);
    }
}

BlockResult Model::Load(const std::string &Path, const char *VertexShader, const char *FragmentShader, bool Embedded, Color color, Blockwindow **Window, int WindowCount)
{
    if (!Meshes.empty())
    {
        warning("Model is already loaded");
        return BLOCK_FAILURE;
    }

    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(Path, aiProcess_Triangulate | aiProcess_GenNormals | aiProcess_JoinIdenticalVertices);

    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
    {
        error("Assimp: %s", importer.GetErrorString());
        return BLOCK_ERR_INIT_FAILED;
    }

    ImportState state;
    size_t slash = Path.find_last_of("/\\");
    state.Directory = (slash == std::string::npos) ? "." : Path.substr(0, slash);

    std::vector<MeshData> all;
    ProcessNode(scene->mRootNode, scene, state, all);

    // state.Paths must stay alive until every mesh has loaded its textures.
    for (MeshData &data : all)
    {
        auto mesh = std::make_unique<Mesh>();
        if (mesh->LoadMeshData(data, VertexShader, FragmentShader, Embedded, color, Window, WindowCount) < 0)
        {
            error("Failed to load a mesh from %s", Path.c_str());
            Unload();
            return BLOCK_FAILURE;
        }
        Meshes.push_back(std::move(mesh));
    }

    rendering("Loaded model %s", Path.c_str());
    return BLOCK_SUCCESS_TRUE;
}

void Model::Draw(int WindowNumber, BlockCamera Camera, bool WireMode, Color color, FloatVector3 Position, FloatVector3 Rotation, FloatVector3 Scale)
{
    for (auto &mesh : Meshes)
        mesh->DrawMesh(WindowNumber, mesh->HasTextures(), Camera, WireMode, color, Position, Rotation, Scale);
}

BlockResult Model::Unload()
{
    for (auto &mesh : Meshes)
        mesh->UnloadMesh();
    Meshes.clear();
    return BLOCK_SUCCESS_TRUE;
}
