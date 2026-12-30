#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Box.h"
#include <chrono>
#include <iostream>
#include <thread>
#include "Util.h"
#include "Camera.h"
#include "Cabin.h"
#include "Hud.h"
#include "Bus.h"
#include "Passenger.h"
#include "Road.h"
#include "Model.h"
#include <cmath>
#include "Map.h"

Camera camera{{-0.55f, 1.45f, 0.0f}};

void mouseCallback(GLFWwindow*, double x, double y)
{
    static double lastX = x;
    static double lastY = y;

    const float dx = static_cast<float>(x - lastX);
    const float dy = static_cast<float>(lastY - y);
    lastX = x;
    lastY = y;

    camera.turn(dx, dy);
}

void mouseButtonCallback(GLFWwindow*, int button, int action, int)
{
    if (action != GLFW_PRESS) return;
    if (button == GLFW_MOUSE_BUTTON_LEFT) addPassenger();
    if (button == GLFW_MOUSE_BUTTON_RIGHT) removePassenger();
}

void keyCallback(GLFWwindow*, int key, int, int action, int)
{
    if (action != GLFW_PRESS)
        return;

    switch (key) {
        case GLFW_KEY_K: boardInspector(); break;
        case GLFW_KEY_R:
            camera.yaw = 0.0f;
            camera.pitch = 0.0f;
            break;
        case GLFW_KEY_1: glEnable(GL_DEPTH_TEST); break;
        case GLFW_KEY_2: glDisable(GL_DEPTH_TEST); break;
        case GLFW_KEY_3: glEnable(GL_CULL_FACE); break;
        case GLFW_KEY_4: glDisable(GL_CULL_FACE); break;
    }
}

static void drawWheel(const Model& wheel, double routeDistance)
{
    const float angle = 12.f * std::sin(routeDistance * 12.0);
    auto model = glm::translate(glm::mat4(1.f), glm::vec3(-0.71f, 1.17f, -0.88f));
    model = glm::rotate(model, glm::radians(-36.f), glm::vec3(1, 0, 0));
    model = glm::rotate(model, glm::radians(angle), glm::vec3(0, 0, 1));
    wheel.draw(glm::scale(model, glm::vec3(0.91f)));
}

int main()
{
    glfwSetErrorCallback([](int, const char* message) {
        std::cerr << message << '\n';
    });
    if (!glfwInit())
        return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = monitor ? glfwGetVideoMode(monitor) : nullptr;
    if (!mode) {
        std::cerr << "Nije dostupna rezolucija glavnog monitora.\n";
        glfwTerminate();
        return 1;
    }

    glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Autobus 3D", monitor, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Greška pri pokretanju GLEW-a.\n";
        glfwTerminate();
        return 1;
    }

    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouseCallback);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glfwSetFramebufferSizeCallback(window, [](GLFWwindow*, int width, int height) {
        glViewport(0, 0, width, height);
    });
    glClearColor(0.60f, 0.80f, 0.92f, 1.0f);

    GLuint program = createShader("Shaders/basic.vert", "Shaders/basic.frag");
    if (!program)
        return endProgram("Kreiranje šejderskog programa nije uspjelo.");

    glUseProgram(program);
    if (!initHud(program)) {
        glDeleteProgram(program);
        return endProgram("Učitavanje studentske kartice nije uspjelo.");
    }
    initializeRoute();
    initializeBus();
    if (!initMap(program)) {
        cleanupMap();
        cleanupHud();
        glDeleteProgram(program);
        return endProgram("Inicijalizacija mape nije uspjela.");
    }
    Model wheel;
    if (!wheel.load(program, "Resources/wheel.obj")) {
        cleanupMap();
        cleanupHud();
        glDeleteProgram(program);
        return endProgram("Učitavanje volana nije uspjelo.");
    }
    initBox(program);
    initScreenLight(program);
    const GLint vpLocation = glGetUniformLocation(program, "viewProjection");
    const GLint cameraLocation = glGetUniformLocation(program, "cameraPosition");
    glUniform3f(glGetUniformLocation(program, "lightPosition"), -40.f, 85.f, 38.f);
    const GLint opacityLocation = glGetUniformLocation(program, "opacity");

    constexpr double frameDuration = 1.0 / 75.0;
    double previousFrame = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        const double frameStart = glfwGetTime();
        updateBus(frameStart - previousFrame);
        previousFrame = frameStart;
        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            break;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(program);

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        if (width > 0 && height > 0) {
            renderMap(width, height);
            const float aspect = static_cast<float>(width) / height;
            const glm::mat4 projection = glm::perspective(glm::radians(60.0f), aspect, 0.1f, 100.0f);
            const glm::mat4 view = camera.viewMatrix();
            const glm::mat4 viewProjection = projection * view;
            glUniformMatrix4fv(vpLocation, 1, GL_FALSE, glm::value_ptr(viewProjection));
            glUniform3fv(cameraLocation, 1, glm::value_ptr(camera.position));
            glUniform1f(opacityLocation, 1.0f);
            drawRoad(getRouteDistance());
            const float opening = getDoorOpening();
            drawCabin(opening);
            drawWheel(wheel, getRouteDistance());
            if (const auto* walk = getPassengerWalk())
                drawPassenger(*walk);
            drawGlass(opacityLocation, opening);
            drawStudentInfo(width, height);
        }
        glfwSwapBuffers(window);

        const double elapsed = glfwGetTime() - frameStart;
        if (elapsed < frameDuration) {
            std::this_thread::sleep_for(std::chrono::duration<double>(frameDuration - elapsed));
        }
    }

    cleanupMap();
    cleanupHud();
    wheel.cleanup();
    destroyBox();
    glDeleteProgram(program);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
