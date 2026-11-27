#include "application.hpp"
#include "ObjectManager.hpp"
#include "Render.hpp"
#include "RenderManager.hpp"
#include "Task.hpp"
#include "TaskManager.hpp"
#include "Thread.hpp"
#include "scene.hpp"
#include "shader.hpp"
#include "Input.hpp"
#include "stbi_impl.hpp"
#include <iostream>
#include <vector>

using namespace CebeciEngine::Render;
using CebeciEngine::Core::App::Object::ObjectManager;
TaskManager& taskManager=TaskManager::instance();
ObjectManager& objectManager=ObjectManager::instance();
RenderManager& renderManager=RenderManager::instance();
namespace CebeciEngine::Core::App {

App::App()=default;
App::~App()=default;

App& App::instance() {
    static App instance;
    return instance;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    App::instance().changeScreenRatio((float)width/(float)height);
}

void App::changeScreenRatio(float ratio){
    screenRatio=ratio;
}

void APIENTRY glDebugOutput(GLenum source,
                            GLenum type,
                            unsigned int id,
                            GLenum severity,
                            GLsizei length,
                            const char* message,
                            const void* userParam)
{
    // İstersen önemsiz bildirimleri (notification) filtreleyebilirsin
    if (id == 131169 || id == 131185 || id == 131218 || id == 131204) return;

    std::cout << "---------------\n";
    std::cout << "Debug mesajı (" << id << "): " << message << "\n";

    switch (source)
    {
        case GL_DEBUG_SOURCE_API:             std::cout << "Kaynak: API"; break;
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   std::cout << "Kaynak: Pencere Sistemi"; break;
        case GL_DEBUG_SOURCE_SHADER_COMPILER: std::cout << "Kaynak: Shader Derleyici"; break;
        case GL_DEBUG_SOURCE_THIRD_PARTY:     std::cout << "Kaynak: Üçüncü Parti"; break;
        case GL_DEBUG_SOURCE_APPLICATION:     std::cout << "Kaynak: Uygulama"; break;
        case GL_DEBUG_SOURCE_OTHER:           std::cout << "Kaynak: Diğer"; break;
    }
    std::cout << "\n";

    switch (type)
    {
        case GL_DEBUG_TYPE_ERROR:               std::cout << "Tip: Hata"; break;
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: std::cout << "Tip: Kullanımdan Kalkan Davranış"; break;
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  std::cout << "Tip: Tanımsız Davranış"; break;
        case GL_DEBUG_TYPE_PORTABILITY:         std::cout << "Tip: Taşınabilirlik"; break;
        case GL_DEBUG_TYPE_PERFORMANCE:         std::cout << "Tip: Performans"; break;
        case GL_DEBUG_TYPE_MARKER:              std::cout << "Tip: İşaretçi"; break;
        case GL_DEBUG_TYPE_PUSH_GROUP:          std::cout << "Tip: Grup Ekle"; break;
        case GL_DEBUG_TYPE_POP_GROUP:           std::cout << "Tip: Grup Çıkar"; break;
        case GL_DEBUG_TYPE_OTHER:               std::cout << "Tip: Diğer"; break;
    }
    std::cout << "\n";

    switch (severity)
    {
        case GL_DEBUG_SEVERITY_HIGH:         std::cout << "Önem: Yüksek"; break;
        case GL_DEBUG_SEVERITY_MEDIUM:       std::cout << "Önem: Orta"; break;
        case GL_DEBUG_SEVERITY_LOW:          std::cout << "Önem: Düşük"; break;
        case GL_DEBUG_SEVERITY_NOTIFICATION: std::cout << "Önem: Bildirim"; break;
    }
    std::cout << "\n\n";
}

void enableOpenGLDebug()
{
    int flags = 0;
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (flags & GL_CONTEXT_FLAG_DEBUG_BIT)
    {
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // Hatayı tam çağrı anında yakalar
        glDebugMessageCallback(glDebugOutput, nullptr);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    }
}

void App::init(char* name,int windowWidth,int windowHeight){
    
    if (glfwInit()) {
        initLog = initLog | 0b10000000;
    }

    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
    
    window = glfwCreateWindow(windowWidth, windowHeight, name, nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        
    }
    else{
        initLog = initLog | 0b01000000;
        glfwMakeContextCurrent(window);
    }

    if (gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        initLog = initLog | 0b00100000;
    }

    enableOpenGLDebug();

    if(initLog & 0b11100000){
        glViewport(0,0,windowWidth,windowHeight);
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
        
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

    }

    screenRatio=(float)windowWidth/(float)windowHeight;
    Input::Input::instance().init(window);
    
    stbi_init();
    taskManager.initMainThread();

}

float App::getScreenRatio(){
    return screenRatio;
}

unsigned int App::addScene(scene* Scene){
    scenesMutex.lock();

    scenes.push_back(Scene);

    scenesMutex.unlock();

    return scenes.size()-1;
}

bool App::removeScene(scene* Scene){
    scenesMutex.lock(); 

    for(unsigned int i=0;i<scenes.size();i++){
        if(scenes.at(i)==Scene){
            scenes.erase(scenes.begin()+i); 
            return true;
        }
    }
    scenesMutex.unlock();
    return false;
}
bool App::removeScene(unsigned int sceneId){
    if(sceneId>=scenes.size()) return false;
    
    scenes.erase(scenes.begin()+sceneId); 
    return true;
}

bool App::isSceneActive(unsigned int sceneId){
    activeScenesMutex.lock();
    for(scene* Scene: activeScenes)
        if(Scene->id==sceneId){
            activeScenesMutex.unlock();
            return true;
        }
    activeScenesMutex.unlock();
    return false;
}

bool App::activateScene(unsigned int sceneId){
    if(sceneId>=scenes.size() || isSceneActive(sceneId)) return false;

    activeScenesMutex.lock();
    activeScenes.push_back(scenes.at(sceneId));
    activeScenesMutex.unlock();

    scenesMutex.lock();

    scenes.at(sceneId)->activate();

    scenesMutex.unlock();

    return true;
}
bool App::deactivateScene(unsigned int sceneId){
    if(isSceneActive(sceneId)){
        activeScenesMutex.lock();
        for(unsigned int i=0;i<activeScenes.size();i++)
            if(activeScenes.at(i)->id==sceneId)
                activeScenes.erase(activeScenes.begin()+i);
        
        activeScenesMutex.unlock();
        return true;
    }else{
        return false;
    }
}
std::vector<scene*>& App::getActiveScenes(){
    return activeScenes;
}

int App::run(){
    if(fault) return 1;
    Input::Input& input= Input::Input::instance();
    if(initLog & 0b11100000){

        glfwSwapBuffers(window);
        glfwPollEvents();

        RenderManager& renderManager= RenderManager::instance();

        MainRenderPass* pass=(MainRenderPass*)renderManager.createRenderPass<MainRenderPass>();

        pass->Init();

        while (!glfwWindowShouldClose(window) && !fault) {
            glClearColor(0.0f, 0.5f, 0.7f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            input.update();

            for(Task::Task* task:taskManager.MainThreadTasks){
                task->run();
            }
    
            renderManager.Render();    

            glfwSwapBuffers(window);
            glfwPollEvents();
        }

        if(fault){
            if(faultLog!=nullptr)
            std::cerr<<faultLog;
        }

        taskManager.deleteAllThreads();
        objectManager.deleteAllObjects();
        renderManager.deleteAllRenderVariables();

        glfwDestroyWindow(window);
        glfwTerminate();
        return 0;
    }
    else{
        return -1;
    }
}
}

