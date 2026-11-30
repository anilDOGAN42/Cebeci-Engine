#pragma once
#include "Mesh.hpp"
#include "RenderPass.hpp"
#include "shader.hpp"
#include "texture.hpp"


class SkyRenderPass:public CebeciEngine::Render::RenderPass{
public:
    SkyRenderPass()=default;

    void Render() override;
    void Init() override;

    CebeciEngine::Render::ShaderProgram* shaderProgram;
    CebeciEngine::Render::Mesh* sky;
    CebeciEngine::Render::Texture::Texture2D* skyTex;
};

class MainRenderPass:public CebeciEngine::Render::RenderPass{
public:
    MainRenderPass()=default;

    void Render() override;
    void Init() override;

    CebeciEngine::Render::ShaderProgram* shaderProgram;
};

class SecondRenderPass:public CebeciEngine::Render::RenderPass{
public:
    SecondRenderPass()=default;

    void Render() override;
    void Init() override;

    CebeciEngine::Render::ShaderProgram* shaderProgram;
};