#version 430 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D uTexture;

void main()
{
    FragColor = vec4(vec3(texture(uTexture, TexCoord) * 1.0),1.0);
}
