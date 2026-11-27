#pragma once
#include "Mesh.hpp"
#include <cstddef>
#include <vector>
namespace CebeciEngine::Render {
class RenderManager;
class RenderPass{
public:
    virtual ~RenderPass()=default;

    void addMesh(Mesh* mesh);

    size_t getShaderProgramIndex();
    size_t getVertexAttributeIndex();

protected:
    friend class RenderManager;
    size_t shaderProgramIndex;
    size_t vertexAttributeIndex;
    
    virtual void Init()=0;

    virtual void Render()=0;

    std::vector<Mesh*> Meshs;

};


}