#version 430 core

layout (location = 0) in vec3 Pos;
layout (location = 1) in vec2 aTexCoord;

void main()
{
    gl_Position = vec4(Pos.x,Pos.y,Pos.z,1)*vec4(0.5,0.25,0,1)+vec4(-0.5,0.75,0,0);

}
