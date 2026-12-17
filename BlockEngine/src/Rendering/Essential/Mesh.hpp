#pragma once

#include <vector>
#include "../../../external/glm/glm/glm.hpp"
#include "../../Debugger/Math/MathUtilities/MathUtilities.hpp"
#include "../Color/Color.hpp"


struct Vertex
{
    FloatVector3 Position;
    Color        Color;
    FloatVector3 UV;
    FloatVector3 Normal;
};


class Mesh
{
    public:
        // mesh data
        std::vector<Vertex>       vertices;
        std::vector<unsigned int> indices;

        //Mesh(vector<Vertex> vertices, vector<unsigned int> indices, vector<Texture> textures);
        //void Draw(Shader &shader);
    private:
        //  render data
        unsigned int VAO, VBO, EBO;

        //void setupMesh();
};  
