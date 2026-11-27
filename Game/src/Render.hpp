#pragma once
#include "RenderPass.hpp"
#include "shader.hpp"

class MainRenderPass:public CebeciEngine::Render::RenderPass{
public:
    MainRenderPass()=default;

    void Render() override;
    void Init() override;

    CebeciEngine::Render::ShaderProgram* shaderProgram;
};