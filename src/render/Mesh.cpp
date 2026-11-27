#include <Mesh.hpp>
#include "ObjectManager.hpp"
#include "RenderManager.hpp"
#include "VBO.hpp"
#include "VertexAttribute.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "application.hpp"

static CebeciEngine::Core::App::App& app=CebeciEngine::Core::App::App::instance();
static CebeciEngine::Render::RenderManager& renderManager=CebeciEngine::Render::RenderManager::instance();

namespace CebeciEngine::Render {
Mesh::Mesh(std::vector<vertex> verticies,unsigned int renderPassIndex):pass(renderManager.getRenderPass(renderPassIndex)),vao(VAO(renderManager.getVertexAttribute(renderManager.getRenderPass(renderPassIndex)->getVertexAttributeIndex()))){
    isSingleton=true;
    this->shaderProgramId=renderManager.getShaderProgram(pass->getShaderProgramIndex())->id;

    this->verticies=verticies;
    this->changeVerticies(&this->verticies);

    RenderManager::instance().getRenderPass(0)->addMesh(this);
}

Mesh::~Mesh(){
}


void Mesh::changeVerticies(std::vector<vertex>* verticies){
    vao.use();
    vbo.changeData(verticies->data(), verticies->size());
    vao.setAttributes();
}

std::vector<vertex>* Mesh::getVerticies(){
    return &this->verticies;
}
}