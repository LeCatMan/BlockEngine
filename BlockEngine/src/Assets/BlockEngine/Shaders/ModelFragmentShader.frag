#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec4 VertexColor;

struct Material { sampler2D texture_diffuse1; };
uniform Material material;
uniform bool HasTexture;
uniform vec4 color;

void main()
{
    vec4 base = HasTexture ? texture(material.texture_diffuse1, TexCoords) : vec4(1.0);
    FragColor = base * VertexColor * color;
}
