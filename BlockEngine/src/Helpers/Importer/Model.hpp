#pragma once

#include <memory>
#include <string>
#include <vector>
#include "../../Rendering/Mesh/Mesh.hpp"

class Model
{
public:
    BlockResult Load(const std::string &Path, const char *VertexShader, const char *FragmentShader, bool Embedded, Color color, Blockwindow **Window, int WindowCount);

    void Draw(int WindowNumber, BlockCamera Camera, bool WireMode, Color color, FloatVector3 Position, FloatVector3 Rotation, FloatVector3 Scale);

    BlockResult Unload();

    Model() = default;
    ~Model() { Unload(); }
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

private:
    // unique_ptr because Mesh can't be copied or moved
    std::vector<std::unique_ptr<Mesh>> Meshes;
};