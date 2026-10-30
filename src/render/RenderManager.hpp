#pragma once
#include "RenderPass.hpp"
#include "application.hpp"
#include "shader.hpp"
#include <vector>
namespace CebeciEngine::Render {

class RenderManager{
public:
    static RenderManager& instance();

    ShaderProgram* createShaderProgram();
    RenderPass* createRenderPass();

private:
    friend class CebeciEngine::Core::App::App;

    void deleteAllRenderVariables();

    RenderManager()=default;
    ~RenderManager()=default;

    std::vector<RenderPass*> RenderPasses;
    std::vector<ShaderProgram*> ShaderPrograms;
    

};

}