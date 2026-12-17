#version 330 core

out vec4 FragColor;

in vec2 TextureCoordinates;
in vec3 VertexColor;

uniform sampler2D Texture;
uniform vec4 color;

void main()
{
    vec4 Sampled = texture(Texture, TextureCoordinates);
    FragColor = Sampled * vec4(VertexColor, 1.0) * color;

    if (FragColor.a < 0.1){discard;}
}