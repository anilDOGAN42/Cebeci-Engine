#include "Render.hpp"
#include <RenderManager.hpp>
#include "VertexAttribute.hpp"
#include "application.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "shader.hpp"
#include "transform.hpp"
#include <fstream>

using namespace CebeciEngine::Render;

static CebeciEngine::Core::App::App& app=CebeciEngine::Core::App::App::instance();
static CebeciEngine::Render::RenderManager& renderManager=CebeciEngine::Render::RenderManager::instance();

void MainRenderPass::Init(){
        std::ifstream vertexShaderFile("./shaders/vs.glsl",std::ios::in | std::ios::binary | std::ios::ate);
        std::ifstream fragmentShaderFile("./shaders/fs.glsl",std::ios::in | std::ios::binary | std::ios::ate);

        std::string vertexShaderSource;
        std::string fragmentShaderSource;

        std::streamsize vertexShaderFileSize = vertexShaderFile.tellg();
        vertexShaderFile.seekg(0, std::ios::beg);

        std::streamsize fragmentShaderFileSize = fragmentShaderFile.tellg();
        fragmentShaderFile.seekg(0, std::ios::beg);

        vertexShaderSource.resize(static_cast<size_t>(vertexShaderFileSize));
        fragmentShaderSource.resize(static_cast<size_t>(fragmentShaderFileSize));


        vertexShaderFile.read(&vertexShaderSource[0], vertexShaderFileSize);
        fragmentShaderFile.read(&fragmentShaderSource[0], fragmentShaderFileSize);

        Shader* VertexShader=new Shader(GL_VERTEX_SHADER,(char*)vertexShaderSource.c_str());
        Shader* FragmentShader=new Shader(GL_FRAGMENT_SHADER,(char*)fragmentShaderSource.c_str());

        VertexShader->compileShader();
        FragmentShader->compileShader();

        shaderProgram= RenderManager::instance().createShaderProgram();

        shaderProgram->attachShader(VertexShader->id);
        shaderProgram->attachShader(FragmentShader->id);

        shaderProgram->linkProgram();

        delete VertexShader;
        delete FragmentShader;

        Vertex::VertexAttribute* attribute=renderManager.createVertexAttribute(sizeof(float)*5);
        attribute->setAttribute(0, GL_FLOAT, sizeof(float), 3);
        attribute->setAttribute(1, GL_FLOAT, sizeof(float), 2);
}


void MainRenderPass::Render(){    
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        shaderProgram->use();

        for(Mesh* mesh:this->Meshs){

                CebeciEngine::Core::Transform* t=mesh->getParent()->getChildByType<CebeciEngine::Core::Transform>();

                Mat4 transform=t->getWorldMatrix();
                Camera::camera* cam=app.getActiveScenes().at(0)->getActiveCamera();

                GLint transformLoc = glGetUniformLocation(shaderProgram->id, "transform");    
                glUniformMatrix4fv(transformLoc,1,GL_TRUE,transform.v);

                GLint uTextureLoc=glGetUniformLocation(shaderProgram->id, "uTexture");
                glUniform1i(uTextureLoc,0);

                cam->lock();

                GLint projection = glGetUniformLocation(shaderProgram->id, "projection");    
                glUniformMatrix4fv(projection,1,GL_FALSE,glm::value_ptr(cam->getProjection()));

                GLint view = glGetUniformLocation(shaderProgram->id, "view");    
                glUniformMatrix4fv(view,1,GL_FALSE,glm::value_ptr(cam->getView()));

                cam->unlock();

                mesh->texture->bind();

                mesh->vao.use();
                mesh->vbo.draw();

        }

}