#pragma once
#include <glad/glad.h>
#include <string>

namespace CebeciEngine::Render{

class RenderManager;
class Shader {
public:
    Shader(GLenum shaderType, std::string source);
    void compileShader();
    ~Shader();

    unsigned int id;

private:
    friend class RenderManager;
    std::string source;
};


class ShaderProgram{
public:

    void attachShader(unsigned int id);
    void linkProgram();
    void use();
    unsigned int id;


private:
    friend class RenderManager;
    ShaderProgram();
    ~ShaderProgram();
};
}