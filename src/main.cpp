#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <soil2/SOIL2.h>  // For SOIL2

#include <cmath>
#include <fstream>
#include <glm/glm.hpp>  // Basic include for GLM
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <memory>
#include <string>

#include "ui.hpp"
#include "animation.hpp"
#include "audioengine.hpp"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "camera.hpp"
#include "color.h"
#include "control.hpp"
#include "entity.hpp"
#include "imgui.h"
#include "inits.h"
#include "object.hpp"
#include "shader.hpp"

/*======== GLOBALS ==========================================================*/
GLuint renderingProgram;
std::shared_ptr<OrbitLayer> base;
PointLight l;
std::unique_ptr<AudioEngine> audio;
int fish = 0;

Score moof;

std::shared_ptr<PhongShader> phongShader;
std::shared_ptr<GouraudShader> gouraudShader;
std::shared_ptr<FlatShader> flatShader;
/*===========================================================================*/

/*======== INITIALIZE OPENGL ================================================*/
void init(GLFWwindow* window) {
    proj = glm::perspective(
        glm::radians(45.0f),  // FOV
        aspect,               // aspect ratio (hard-coded for now)
        0.1f,                 // near plane
        1000.0f               // far plane
    );
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    phongShader = std::make_shared<PhongShader>();
    gouraudShader = std::make_shared<GouraudShader>();
    flatShader = std::make_shared<FlatShader>();

    std::shared_ptr<Texture> rowboat = std::make_shared<Texture>("../models/rowboat.jpg");
    base = std::make_shared<OrbitLayer>("../models/rowboat.obj", phongShader, rowboat);
    base->body->setShininess(70.0f);

    std::shared_ptr<Texture> fish = std::make_shared<Texture>("../models/clownfish.jpg");
    std::shared_ptr<Texture> tutel = std::make_shared<Texture>("../models/turtle.jpg");
    std::shared_ptr<Texture> shar = std::make_shared<Texture>("../models/tamos.png");
    std::shared_ptr<Texture> car = std::make_shared<Texture>("../models/Maxwell.png");

    std::shared_ptr<OrbitLayer> turtle = std::make_shared<OrbitLayer>("../models/sea-turtle.obj", phongShader, tutel);
    turtle->body->setShininess(60.0f);
    turtle->body->scale(1.0f);

    std::shared_ptr<OrbitLayer> maxwell = std::make_shared<OrbitLayer>("../models/maxwell.obj", phongShader, car);
    maxwell->body->setShininess(60.0f);
    maxwell->body->scale(glm::vec3(0.1f, 0.03f, 0.15f));

    std::shared_ptr<OrbitLayer> teapot = std::make_shared<OrbitLayer>("../models/utah_teapot_full.obj", phongShader);
    teapot->body->setShininess(100.0f);
    teapot->body->setColor(HEX2GL(0xF62225));
    teapot->body->scale(0.1);

    std::shared_ptr<OrbitLayer> clownfish1 = std::make_shared<OrbitLayer>("../models/clownfish.obj", phongShader, fish);
    clownfish1->body->setShininess(60.0f);

    clownfish1->body->translate(glm::vec3(0, -0.5, 0));
    clownfish1->body->scale(15.0f);

    std::shared_ptr<OrbitLayer> tamosball = std::make_shared<OrbitLayer>("../models/sphere.obj", phongShader, shar);
    tamosball->body->setShininess(60.0f);
    tamosball->body->scale(.18f);

    tamosball->below = std::move(teapot);

    tamosball->below2 = std::move(turtle);
    clownfish1->below = std::move(maxwell);
    base->below = std::move(clownfish1);

    base->below2 = std::move(tamosball);

    l.setAmb(glm::vec3(0.9f, 0.9f, 0.9f));

    audio = std::make_unique<AudioEngine>();

    std::cout << audio->registerEffect("snd_fish", "/home/LaserBread/Music/Soundboard/Fish.mp3", 12) << std::endl;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 410 core");
    loadFonts();
}
/*===========================================================================*/
void imguiDisp(GLFWwindow* window) {

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImVec2 textSize = ImGui::CalcTextSize("Captile DX");
    ImGui::Begin(
        "##buttons",
        nullptr,
        ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoBackground |
            ImGuiWindowFlags_AlwaysAutoResize);

    if (ImGui::Button("fish##fis2")) {
        audio->playEffect("snd_fish");
        fish++;
        moof.update(fish,1,glfwGetTime());
    }

    if (ImGui::Button("fish##fis1", ImVec2(180.0f, 50.0f))) {
        audio->playEffect("snd_fish");
        fish += 3;
        moof.update(fish,3,glfwGetTime());
    }

    if (ImGui::Button("anti-fish##antifis", ImVec2(180.0f, 50.0f))) {
        audio->playEffect("snd_fish");
        fish--;
        moof.update(fish,-1,glfwGetTime());
    }

    ImGui::End();
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    
    moof.draw(glfwGetTime());

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
/*======== DISPLAY ==========================================================*/
void display(GLFWwindow* window, double currentTime, Camera* cam) {
    /*-------- CLEAR SCREEN -------------------------------------------------*/
    glClearColor(HEX2GLA(0x000000));
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    /*-----------------------------------------------------------------------*/
    base->below->resetTransform();
    base->below->translate(glm::vec3(sin(0.25 * currentTime * glm::pi<double>()) * 3.0, cos(0.25 * currentTime * glm::pi<double>()) * 2.0, 0));
    base->below->rotate(currentTime * 20, glm::vec3(0.0f, 0.0f, 1.0f));

    base->below->below->resetTransform();
    base->below->below->translate(glm::vec3(cos(0.25 * currentTime * glm::pi<double>()) * 1.0, 0, sin(0.25 * currentTime * glm::pi<double>())));
    base->below->below->rotate(currentTime * 40, glm::vec3(0.0f, 0.0f, 1.0f));

    base->below2->resetTransform();
    base->below2->translate(glm::vec3(0, sin(0.25 * currentTime * glm::pi<double>()) * 2, 2.0f));
    base->below2->scale(sin(0.25 * currentTime * glm::pi<double>()) + 0.5);

    base->below2->below->resetTransform();
    base->below2->below->translate(glm::vec3(0, 0.0f, sin(0.25 * currentTime * glm::pi<double>()) * 2));

    base->below2->below2->resetTransform();
    base->below2->below2->translate(glm::vec3(cos(0.25 * currentTime * glm::pi<double>()) * 2, 0.0f, 0));

    base->draw(cam->lookAt(), proj, l);
}
/*===========================================================================*/

/*======== MAIN =============================================================*/
int main() {
    std::cout << "Starting up\n";
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    Camera cam = Camera(
        glm::vec3(-2.49939, 1.75895, 5.98719),
        glm::vec3(0.403223, -0.205086, -0.891824),
        glm::vec3(0.0f, 1.0f, 0.0f),
        0.5f);

    /*-------- CREATE GLFW WINDOW -------------------------------------------*/
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);  // Needed for MacOS`
    GLFWwindow* window = glfwCreateWindow(windowWd, windowHt, "OpenGL Test", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        return -1;
    }
    /*-----------------------------------------------------------------------*/

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, whenWindowResized);
    setCamera(&cam);
    setControls(window);

    if (startGlew() != 0) return 1;  // Try to start GLEW
    glfwSwapInterval(1);             // enables Vsync3

    init(window);
    /*-------- RUN PROGRAM --------------------------------------------------*/
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        delta = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (!paused) {
            if (pickedUpLight) l.setPos(cam.getPos());
            frameDispatch(window, delta);
            display(window, getTime(), &cam);
        }
        imguiDisp(window);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    /*-----------------------------------------------------------------------*/

    /*-------- CLOSE PROGRAM ------------------------------------------------*/
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
    /*-----------------------------------------------------------------------*/
}
/*===========================================================================*/
