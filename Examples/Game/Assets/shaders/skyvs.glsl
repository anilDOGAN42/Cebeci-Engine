#version 430 core

layout (location = 0) in vec3 Pos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 projection;
uniform mat4 view;

void main()
{
    mat4 viewNoTranslation = mat4(mat3(view));
    vec3 scaledPos = Pos * 20.0;
    gl_Position = projection * viewNoTranslation * vec4(scaledPos, 1.0);
    TexCoord = aTexCoord;
}