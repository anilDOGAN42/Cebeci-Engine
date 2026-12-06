#version 430 core

out vec4 FragColor;

void main()
{
    vec3 red=vec3(1.0,0.0,0.0);
    vec3 green=vec3(0.0,1.0,0.0);

    vec3 color=red + green;

    FragColor = vec4(color.x,color.y,color.z,1);
}
