#include "RenderPass.hpp"

namespace CebeciEngine::Render {

void RenderPass::addMesh(Mesh* mesh){
    this->Meshs.push_back(mesh);
}


size_t RenderPass::getShaderProgramIndex(){
    return shaderProgramIndex;
}
size_t RenderPass::getVertexAttributeIndex(){
    return vertexAttributeIndex;
}

}