#include "RenderManager.hpp"
#include "RenderPass.hpp"
#include "VertexAttribute.hpp"
#include "shader.hpp"

namespace CebeciEngine::Render {

void RenderManager::deleteAllRenderVariables(){
    for(RenderPass* pass:this->RenderPasses) delete pass;
    for(ShaderProgram* program:this->ShaderPrograms) delete program;
    for(Vertex::VertexAttribute* attr:this->VertexAttributes) delete attr;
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

Vertex::VertexAttribute* RenderManager::createVertexAttribute(size_t totalSize){
    Vertex::VertexAttribute* attribute=new  Vertex::VertexAttribute(totalSize);
    this->VertexAttributes.push_back(attribute);

    return attribute;
}

void RenderManager::Render(){
    for(RenderPass* pass:this->RenderPasses)
        pass->Render();
}

RenderPass* RenderManager::getRenderPass(unsigned int id){
    return this->RenderPasses.at(id);
}

ShaderProgram* RenderManager::getShaderProgram(unsigned int id){
    return this->ShaderPrograms.at(id);
}
Vertex::VertexAttribute* RenderManager::getVertexAttribute(unsigned int id){
    return this->VertexAttributes.at(id);
}

}