#include "shader.hpp"
#include <string>

namespace CebeciEngine::Render{
Shader::Shader(GLenum shaderType, std::string source) {
    this->id=glCreateShader(shaderType);
    const char* sourcePtr = source.c_str();
    glShaderSource(id, 1, &sourcePtr, nullptr);
}


void Shader::compileShader(){
    glCompileShader(id);

}

Shader::~Shader(){
    if(id!=0)
        glDeleteShader(id);
}

ShaderProgram::ShaderProgram(){
    id=glCreateProgram();
}

void ShaderProgram::attachShader(unsigned int shaderId){
    glAttachShader(id,shaderId);
}

void ShaderProgram::linkProgram(){
    glLinkProgram(id);
}

void ShaderProgram::use(){
    glUseProgram(id);
}

ShaderProgram::~ShaderProgram(){
    if(id!=0)
        glDeleteProgram(id);
}
}