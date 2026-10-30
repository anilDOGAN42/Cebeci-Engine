#pragma once
#include <cstddef>
namespace CebeciEngine::Render {
class RenderManager;
class RenderPass{
public:

private:
    friend class RenderManager;

    RenderPass()=default;
    virtual ~RenderPass()=default;
    

    //virtual void enableRules();

    size_t shaderProgramIndex;

};


}