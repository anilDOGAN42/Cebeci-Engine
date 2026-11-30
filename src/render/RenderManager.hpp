#pragma once
#include "RenderPass.hpp"
#include "VertexAttribute.hpp"
#include "application.hpp"
#include "shader.hpp"
#include <vector>
namespace CebeciEngine::Render {

class RenderManager{
public:
    static RenderManager& instance();

    ShaderProgram* createShaderProgram();

    template<typename T>
    RenderPass* createRenderPass(){
        RenderPass* pass= new T();
        this->RenderPasses.push_back(pass);

        return pass;
    }
    Vertex::VertexAttribute* createVertexAttribute(size_t totalSize);

    RenderPass* getRenderPass(unsigned int id);
    ShaderProgram* getShaderProgram(unsigned int id);
    Vertex::VertexAttribute* getVertexAttribute(unsigned int id);

    void Render();
    void initPasses();// This function is for Render Engine. The Render Engine must define this fuction

private:
    friend class CebeciEngine::Core::App::App;

    void deleteAllRenderVariables();

    RenderManager()=default;
    ~RenderManager()=default;

    std::vector<RenderPass*> RenderPasses;
    std::vector<ShaderProgram*> ShaderPrograms;
    std::vector<Vertex::VertexAttribute*> VertexAttributes;

};

}