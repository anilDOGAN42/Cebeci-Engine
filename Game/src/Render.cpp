#include "Render.hpp"
#include <RenderManager.hpp>
#include "Mesh.hpp"
#include "VertexAttribute.hpp"
#include "application.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "shader.hpp"
#include "texture.hpp"
#include "transform.hpp"
#include <fstream>
#include <iostream>

using namespace CebeciEngine::Render;

static CebeciEngine::Core::App::App& app=CebeciEngine::Core::App::App::instance();
static CebeciEngine::Render::RenderManager& renderManager=CebeciEngine::Render::RenderManager::instance();

static std::vector<vertex> skyVert = {
    // 1. Ön yüz (z = -0.5) -> Orta sıra, 2. sütun [0.25..0.50, 0.333333..0.666667]
    vertex{{-0.5f, -0.5f, -0.5f}, {0.25f, 0.333333f}},
    vertex{{-0.5f,  0.5f, -0.5f}, {0.25f, 0.666667f}},
    vertex{{ 0.5f, -0.5f, -0.5f}, {0.50f, 0.333333f}},
    vertex{{-0.5f,  0.5f, -0.5f}, {0.25f, 0.666667f}},
    vertex{{ 0.5f,  0.5f, -0.5f}, {0.50f, 0.666667f}},
    vertex{{ 0.5f, -0.5f, -0.5f}, {0.50f, 0.333333f}},

// 2. Sol yüz (x = -0.5) -> Orta sıra, 1. sütun [0.00..0.25, 0.333333..0.666667] (u ekseninde çevrilmiş)
    vertex{{-0.5f, -0.5f, -0.5f}, {0.25f, 0.333333f}},
    vertex{{-0.5f,  0.5f, -0.5f}, {0.25f, 0.666667f}},
    vertex{{-0.5f, -0.5f,  0.5f}, {0.00f, 0.333333f}},
    vertex{{-0.5f,  0.5f, -0.5f}, {0.25f, 0.666667f}},
    vertex{{-0.5f,  0.5f,  0.5f}, {0.00f, 0.666667f}},
    vertex{{-0.5f, -0.5f,  0.5f}, {0.00f, 0.333333f}},

    // 3. Alt yüz (y = -0.5) -> Alt sıra, 2. sütun [0.25..0.50, 0.00..0.333333]
    vertex{{-0.5f, -0.5f, -0.5f}, {0.25f, 0.333333f}},
    vertex{{-0.5f, -0.5f,  0.5f}, {0.25f, 0.000000f}},
    vertex{{ 0.5f, -0.5f, -0.5f}, {0.50f, 0.333333f}},
    vertex{{-0.5f, -0.5f,  0.5f}, {0.25f, 0.000000f}},
    vertex{{ 0.5f, -0.5f,  0.5f}, {0.50f, 0.000000f}},
    vertex{{ 0.5f, -0.5f, -0.5f}, {0.50f, 0.333333f}},

    // 4. Üst yüz (y = +0.5) -> Üst sıra, 2. sütun [0.25..0.50, 0.666667..1.00]
    vertex{{-0.5f,  0.5f, -0.5f}, {0.25f, 0.666667f}},
    vertex{{-0.5f,  0.5f,  0.5f}, {0.25f, 1.000000f}},
    vertex{{ 0.5f,  0.5f, -0.5f}, {0.50f, 0.666667f}},
    vertex{{-0.5f,  0.5f,  0.5f}, {0.25f, 1.000000f}},
    vertex{{ 0.5f,  0.5f,  0.5f}, {0.50f, 1.000000f}},
    vertex{{ 0.5f,  0.5f, -0.5f}, {0.50f, 0.666667f}},

    // 5. Arka yüz (z = +0.5) -> Orta sıra, 4. sütun [0.75..1.00, 0.333333..0.666667]
    vertex{{-0.5f, -0.5f,  0.5f}, {1.00f, 0.333333f}},
    vertex{{-0.5f,  0.5f,  0.5f}, {1.00f, 0.666667f}},
    vertex{{ 0.5f, -0.5f,  0.5f}, {0.75f, 0.333333f}},
    vertex{{-0.5f,  0.5f,  0.5f}, {1.00f, 0.666667f}},
    vertex{{ 0.5f,  0.5f,  0.5f}, {0.75f, 0.666667f}},
    vertex{{ 0.5f, -0.5f,  0.5f}, {0.75f, 0.333333f}},

    // 6. Sağ yüz (x = +0.5) -> Orta sıra, 3. sütun [0.50..0.75, 0.333333..0.666667]
    vertex{{ 0.5f, -0.5f, -0.5f}, {0.50f, 0.333333f}},
    vertex{{ 0.5f,  0.5f, -0.5f}, {0.50f, 0.666667f}},
    vertex{{ 0.5f, -0.5f,  0.5f}, {0.75f, 0.333333f}},
    vertex{{ 0.5f,  0.5f, -0.5f}, {0.50f, 0.666667f}},
    vertex{{ 0.5f,  0.5f,  0.5f}, {0.75f, 0.666667f}},
    vertex{{ 0.5f, -0.5f,  0.5f}, {0.75f, 0.333333f}},
};

//Defining the initPasses function of RenderManager. 
void CebeciEngine::Render::RenderManager::initPasses(){
        SkyRenderPass*    skypass=(SkyRenderPass*)this->createRenderPass<SkyRenderPass>();
        MainRenderPass*   pass=(MainRenderPass*)this->createRenderPass<MainRenderPass>();
        SecondRenderPass* pass2=(SecondRenderPass*)this->createRenderPass<SecondRenderPass>();
        
        skypass->Init();
        pass->   Init();
        pass2->  Init();
}

void SkyRenderPass::Init(){
        std::ifstream vertexShaderFile("./shaders/skyvs.glsl",std::ios::in | std::ios::binary | std::ios::ate);
        std::ifstream fragmentShaderFile("./shaders/skyfs.glsl",std::ios::in | std::ios::binary | std::ios::ate);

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

        this->vertexAttributeIndex=0;

        this->sky=new Mesh(skyVert,0);
        this->skyTex=new Texture::Texture2D((char*)"./textures/sky.png");

}

void SkyRenderPass::Render(){
        glEnable(GL_BLEND);  
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        shaderProgram->use();

        Camera::camera* cam=app.getActiveScenes().at(0)->getActiveCamera();

        GLint uTextureLoc=glGetUniformLocation(shaderProgram->id, "uTexture");
        glUniform1i(uTextureLoc,0);

        cam->lock();

        GLint projection = glGetUniformLocation(shaderProgram->id, "projection");    
        glUniformMatrix4fv(projection,1,GL_FALSE,glm::value_ptr(cam->getProjection()));

        GLint view = glGetUniformLocation(shaderProgram->id, "view");    
        glUniformMatrix4fv(view,1,GL_FALSE,glm::value_ptr(cam->getView()));

        cam->unlock();

        skyTex->bind();

        sky->vao.use();
        sky->vbo.draw();

        
}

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

        this->vertexAttributeIndex=1;
}



void MainRenderPass::Render(){    
        glEnable(GL_BLEND);  
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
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

                Texture::Texture2D* texture=mesh->getParent()->getChildByType<Texture::Texture2D>();
                texture->bind();

                mesh->vao.use();
                mesh->vbo.draw();

        }

}

void SecondRenderPass::Init(){
        std::ifstream vertexShaderFile("./shaders/vs2.glsl",std::ios::in | std::ios::binary | std::ios::ate);
        std::ifstream fragmentShaderFile("./shaders/fs2.glsl",std::ios::in | std::ios::binary | std::ios::ate);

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

        this->vertexAttributeIndex=2;
}


void SecondRenderPass::Render(){    
        glEnable(GL_BLEND);
        glDisable(GL_DEPTH_TEST);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        shaderProgram->use();

        for(Mesh* mesh:this->Meshs){

                mesh->vao.use();
                mesh->vbo.draw();
        }

}