#version 330 core

out vec4 FragColor;

in vec2 TextureCoordinates;
in vec3 VertexColor;

uniform sampler2D Texture;
uniform vec4 color;

uniform sampler2D texture_diffuse1;
uniform sampler2D texture_diffuse2;
uniform sampler2D texture_diffuse3;
uniform sampler2D texture_specular1;
uniform sampler2D texture_specular2;
uniform sampler2D texture_specular3;

void main()
{
    vec4 Sampled = texture(Texture, TextureCoordinates);
    FragColor = Sampled * vec4(VertexColor, 1.0) * color;

    if (FragColor.a < 0.1){discard;}
}