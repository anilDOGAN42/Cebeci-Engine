#include <CebeciEngine.hpp>
#include "Input.hpp"
#include "Mesh.hpp"
#include "Task.hpp"
#include "TaskManager.hpp"
#include "Thread.hpp"
#include "camera.hpp"
#include "node.hpp"
#include "scene.hpp"
#include "texture.hpp"
#include "transform.hpp"
#include "vertex.hpp"
#include <vector>
#include <glm/fwd.hpp>

using namespace CebeciEngine;
using namespace CebeciEngine::Core;
using namespace CebeciEngine::Render;
using namespace std::chrono_literals;

static bool a=false,b=false;

static App::App* app;

static Camera::camera3D* cam;

static scene* sahne;

static node* Obje;
static Mesh* objeMesh;

static std::vector<vertex> mesh={
        vertex{{-0.5,-0.5,-0.5},{0,0}},
        vertex{{-0.5,0.5,-0.5},{0,1}},
        vertex{{0.5,-0.5,-0.5},{1,0}},
        vertex{{-0.5,0.5,-0.5},{0,1}},
        vertex{{0.5,0.5,-0.5},{1,1}},
        vertex{{0.5,-0.5,-0.5},{1,0}},

        
        vertex{{-0.5,-0.5,-0.5},{0,0}},
        vertex{{-0.5,0.5,-0.5},{0,1}},
        vertex{{-0.5,-0.5,0.5},{1,0}},
        vertex{{-0.5,0.5,-0.5},{0,1}},
        vertex{{-0.5,0.5,0.5},{1,1}},
        vertex{{-0.5,-0.5,0.5},{1,0}},

        
        vertex{{-0.5,-0.5,-0.5},{0,0}},
        vertex{{-0.5,-0.5,0.5},{0,1}},
        vertex{{0.5,-0.5,-0.5},{1,0}},
        vertex{{-0.5,-0.5,0.5},{0,1}},
        vertex{{0.5,-0.5,0.5},{1,1}},
        vertex{{0.5,-0.5,-0.5},{1,0}},


        vertex{{-0.5,0.5,-0.5},{0,0}},
        vertex{{-0.5,0.5,0.5},{0,1}},
        vertex{{0.5,0.5,-0.5},{1,0}},
        vertex{{-0.5,0.5,0.5},{0,1}},
        vertex{{0.5,0.5,0.5},{1,1}},
        vertex{{0.5,0.5,-0.5},{1,0}},


        vertex{{-0.5,-0.5,0.5},{0,0}},
        vertex{{-0.5,0.5,0.5},{0,1}},
        vertex{{0.5,-0.5,0.5},{1,0}},
        vertex{{-0.5,0.5,0.5},{0,1}},
        vertex{{0.5,0.5,0.5},{1,1}},
        vertex{{0.5,-0.5,0.5},{1,0}},

        
        vertex{{0.5,-0.5,-0.5},{0,0}},
        vertex{{0.5,0.5,-0.5},{0,1}},
        vertex{{0.5,-0.5,0.5},{1,0}},
        vertex{{0.5,0.5,-0.5},{0,1}},
        vertex{{0.5,0.5,0.5},{1,1}},
        vertex{{0.5,-0.5,0.5},{1,0}},

};

static std::vector<vertex> triangle{
    vertex{{-1,-1,0},{0,0}},
    vertex{{-1,1,0},{0,1}},
    vertex{{1,-1,0},{1,0}},
    vertex{{-1,1,0},{0,1}},
    vertex{{1,1,0},{1,1}},
    vertex{{1,-1,0},{1,0}},

};

class CameraUpdate:public Task{
public:
    void Update(double deltaTime) override{
        App::Input::Input& input = App::Input::Input::instance();

        float speed = 1.5f;
        unsigned int sensivity=5;

        cam->lock();
        glm::vec3 camRotation=cam->camRotation;
        glm::vec3 camPosition=cam->camPosition;
        cam->unlock();

        glm::vec3 forward,right;

        float pitch = glm::radians(camRotation.x);
        float yaw   = glm::radians(camRotation.y);

        forward.x = cos(pitch) * sin(yaw);
        forward.y = sin(pitch);
        forward.z = cos(pitch) * cos(yaw);

        forward = glm::normalize(forward);

        right = glm::normalize(glm::cross(forward, glm::vec3(0,1,0)));

        if(input.isKeyPressed(KEY_ESCAPE)){
            if(b){
                b=false;
                input.lockMouse();
            }
            else{
                b=true;
                input.freeMouse();
            }
        }
        if (input.isKeyDown(KEY_LEFT_SHIFT)){
            speed*=3;
        } 
        if (input.isKeyDown(KEY_W)){
            cam->lock();
            cam->camPosition += forward * (float)(speed * deltaTime);
            cam->unlock();
        } 
        if (input.isKeyDown(KEY_S)){
            cam->lock();
            cam->camPosition -= forward * (float)(speed * deltaTime);
            cam->unlock();
        }
        if (input.isKeyDown(KEY_A)){
            cam->lock();
            cam->camPosition -= right * (float)(speed * deltaTime);
            cam->unlock();
        }
        if (input.isKeyDown(KEY_D)){
            cam->lock();
            cam->camPosition += right * (float)(speed * deltaTime);
            cam->unlock();
        }

        cam->lock();
        cam->camRotation.y -= input.getMouseDX() * deltaTime * sensivity;
        cam->camRotation.x -= input.getMouseDY() * deltaTime * sensivity;

        cam->calculate();
        cam->unlock();
    }
};

class moveObject:public Task{
private:
    App::Input::Input& input= App::Input::Input::instance();
    node* obje=(node*)this->getParent();
    std::vector<node*> objeler;
    unsigned int objeIndex=0;
public:
    void Start() override{
        objeler = sahne->getNodes();
    }

    void Update(double deltaTime) override{

        bool print=false;

        static bool removed=false;
        
        if (input.isKeyPressed(KEY_J)){
            if(objeIndex>=objeler.size()-1) {
                objeIndex=0;
            }else{
                objeIndex++;
            }
        }
        if (input.isKeyPressed(KEY_K)){
            if(objeIndex==0) {
                objeIndex=2;
            }else{
                objeIndex--;
            }
        }

        obje=objeler.at(objeIndex);

        if (input.isKeyDown(KEY_Z)){
            obje->getChildByType<Transform>()->setRotation({0,0,0});
            print=true;
        }
        if (input.isKeyDown(KEY_UP)){
            obje->getChildByType<Transform>()->RotateZ(-10*deltaTime);
        }
        if (input.isKeyDown(KEY_DOWN)){
            obje->getChildByType<Transform>()->RotateZ(10*deltaTime);
            print=true;
        }
        if (input.isKeyDown(KEY_LEFT)){
            obje->getChildByType<Transform>()->RotateY(10*deltaTime);
            print=true;
        }
        if (input.isKeyDown(KEY_RIGHT)){
            obje->getChildByType<Transform>()->RotateY(-10*deltaTime);
            print=true;
        }
        if (input.isKeyDown(KEY_Q)){
            obje->getChildByType<Transform>()->RotateX(10*deltaTime);
            print=true;
        }
        if (input.isKeyDown(KEY_E)){
            obje->getChildByType<Transform>()->RotateX(-10*deltaTime);
            print=true;
        }

    }

};

class negativeDeltaTimeTask:public Task{
public:
    void Update(double deltaTime) override{

    }
};
class initTask:public Task{
public:
    void Init() override{

        negativeDeltaTimeTask* negative=new negativeDeltaTimeTask{};
        negative->activate();
        TaskManager::instance().addTaskToMainThread(negative);

        Obje=new node();
        objeMesh=new Mesh(mesh,1);
        Obje->addChild(new Texture::Texture2D((char*)"./textures/tile_1.png"));

        cam=new Camera::camera3D(100.0f,90.0f);

        cam->camPosition={0,0,3};
        cam->camRotation={0,0,0};

        cam->calculate();

        Obje->addChild(objeMesh);

        moveObject* moveObjectTask=new moveObject;
        Obje->addChild(moveObjectTask);

        
        node* ObjeChild=new node{};
        ObjeChild->addChild(new Mesh(mesh,1));
        ObjeChild->addChild(new Texture::Texture2D((char*)"./textures/tile_1.png"));

        ObjeChild->getChildByType<Transform>()->setPosition({-3,0,0});

        node* childChild=new node{};
        childChild->addChild(new Mesh(mesh,1));
        childChild->addChild(new Texture::Texture2D((char*)"./textures/tile_1.png"));

        childChild->getChildByType<Transform>()->setPosition({-3,0,0});

        ObjeChild->addChild(childChild);

        Obje->addChild(ObjeChild);
        sahne->addChild(Obje);
        sahne->setCamera(cam);

        node* tri=new node();
        tri->addChild(new Mesh(triangle,2));

        sahne->addChild(tri);

        sahne->activate();
        
        TaskManager& taskManager=TaskManager::instance();

        CameraUpdate *task=new CameraUpdate;
        task->activate();

        taskManager.addTaskToMainThread(moveObjectTask);
        taskManager.addTaskToMainThread(task);

    }

};

int main() {
    app=&App::App::instance();

    app->init((char*)"Game", 800, 800);

    sahne=new scene();
    app->activateScene(app->addScene(sahne));

    initTask* InitTask=new initTask{};

    InitTask->activate();

    TaskManager::instance().addTaskToMainThread(InitTask);

    return app->run();;
}
