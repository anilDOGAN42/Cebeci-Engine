#pragma once
#include "VAO.hpp"
#include "VBO.hpp"
#include "node.hpp"
#include "texture.hpp"
#include "vertex.hpp"
#include <cstddef>
#include <vector>
#include <Object.hpp>

namespace CebeciEngine {
namespace Core{class node;}
using Core::node;
namespace Render{
class RenderPass;
class Mesh:public CebeciEngine::Core::App::Object::Object{
public:
    Mesh(std::vector<vertex> verticies,unsigned int renderPassIndex);
    ~Mesh();

    void changeVerticies(std::vector<vertex>* verticies);

    std::vector<vertex>* getVerticies();

    VBO vbo;
    VAO vao;

    Texture::Texture2D* texture;
private:
    std::vector<vertex> verticies;

    size_t shaderProgramId;
    RenderPass* pass;
};
}
}