#version 330 core
layout (location = 0) in vec3 LocalPosition;
layout (location = 1) in vec3 LocalColor;
layout (location = 2) in vec2 LocalTextureCoordinates;

out vec3 VertexColor;
out vec2 TextureCoordinates;

uniform mat4 Transform;
uniform mat4 View;
uniform mat4 Projection;

void main()
{
    gl_Position = Projection * View * Transform * vec4(LocalPosition, 1.0);
    VertexColor = LocalColor;
    TextureCoordinates = LocalTextureCoordinates;
}