#include "RenderManager.hpp"
#include "RenderPass.hpp"
#include "shader.hpp"

namespace CebeciEngine::Render {

void RenderManager::deleteAllRenderVariables(){
    for(RenderPass* pass:this->RenderPasses) delete pass;
    for(ShaderProgram* program:this->ShaderPrograms) delete program;
}

RenderManager& RenderManager::instance(){
    static RenderManager instance;
    return instance;
}

ShaderProgram* RenderManager::createShaderProgram(){
    ShaderProgram* program=new ShaderProgram();
    this->ShaderPrograms.push_back(program);

    return program;
}

RenderPass* RenderManager::createRenderPass(){
    RenderPass* pass= new RenderPass();
    this->RenderPasses.push_back(pass);

    return pass;
}

}