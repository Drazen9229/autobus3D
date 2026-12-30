#include "Map.h"
#include "Box.h"
#include "Bus.h"
#include "Util.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <string>
#include <vector>

namespace {
    constexpr int width = 1024, height = 576;
    const glm::mat4 projection = glm::ortho(0.f, float(width), 0.f, float(height));
    const glm::vec3 red(0.92f, 0.18f, 0.22f);
    const glm::vec3 cyan(0.28f, 0.88f, 0.94f);
    const glm::vec3 gold(1.0f, 0.76f, 0.16f);
    enum Mode { Scene, Solid, Circle, Image, Digit, Screen };
    GLuint fbo, mapTexture, routeVAO, routeVBO;
    GLuint bus, digits, openDoors, closedDoors, inspector;
    GLint modeLocation, modelLocation, colorLocation, digitLocation;
    GLsizei routeVertexCount;

    // Ruta, stanice i ikonica autobusa koriste iste koordinate na mapi.
    glm::vec2 mapPoint(Point2D point)
    {
        return {385 + 390 * point.x, 286 + 265 * point.y};
    }

    // Traka od trouglova ima istu širinu i na drajverima bez debelih GL linija.
    void initRouteStrip()
    {
        const auto& points = getRoutePoints();
        const auto count = points.size();
        std::vector<glm::vec2> strip;
        for (std::size_t i = 0; i <= count; ++i) {
            const auto center = mapPoint(points[i % count]);
            const auto prev = mapPoint(points[(i + count - 1) % count]);
            const auto next = mapPoint(points[(i + 1) % count]);
            const auto tangent = glm::normalize(next - prev);
            const glm::vec2 offset = 6.f * glm::vec2(-tangent.y, tangent.x);
            strip.push_back(center + offset);
            strip.push_back(center - offset);
        }
        routeVertexCount = static_cast<GLsizei>(strip.size());
        glGenVertexArrays(1, &routeVAO);
        glGenBuffers(1, &routeVBO);
        glBindVertexArray(routeVAO);
        glBindBuffer(GL_ARRAY_BUFFER, routeVBO);
        glBufferData(GL_ARRAY_BUFFER, strip.size() * sizeof(glm::vec2), strip.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), nullptr);
        glEnableVertexAttribArray(0);
        glBindVertexArray(0);
    }

    GLuint loadIcon(const char* path)
    {
        GLuint texture = loadImageToTexture(path);
        if (!texture) return 0;
        glBindTexture(GL_TEXTURE_2D, texture);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        return texture;
    }

    void quad(Mode mode, glm::vec2 center, glm::vec2 size, glm::vec3 color = glm::vec3(1))
    {
        auto model = glm::translate(projection, glm::vec3(center, 0));
        model = glm::scale(model, glm::vec3(size, 1));
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
        glUniform1i(modeLocation, mode);
        glUniform3fv(colorLocation, 1, glm::value_ptr(color));
        drawBoxFront();
    }

    void icon(GLuint texture, glm::vec2 center, glm::vec2 size)
    {
        glBindTexture(GL_TEXTURE_2D, texture);
        quad(Image, center, size);
    }

    void number(int value, glm::vec2 center, float size)
    {
        const std::string text = std::to_string(value);
        const float step = size * 0.66f;
        center.x -= (text.size() - 1) * step / 2;
        glBindTexture(GL_TEXTURE_2D, digits);
        for (char c : text) {
            glUniform1i(digitLocation, c - '0');
            quad(Digit, center, {size, size});
            center.x += step;
        }
    }

    void drawIndicators()
    {
        quad(Solid, {890, 288}, {268, 576}, {0.055f, 0.14f, 0.21f});
        quad(Solid, {757, 288}, {4, 576}, cyan);

        // Putnici i kazne. Boja ikone karte razlikuje je od broja putnika.
        quad(Circle, {815, 492}, {39, 39}, cyan);
        quad(Solid, {815, 449}, {60, 33}, cyan);
        number(getPassengerCount(), {935, 470}, 88);
        quad(Solid, {815, 336}, {66, 50}, gold);
        quad(Solid, {815, 344}, {46, 7}, {0.1f, 0.15f, 0.2f});
        quad(Solid, {807, 329}, {30, 6}, {0.1f, 0.15f, 0.2f});
        const int fines = getTotalFines();
        const float size = std::min(84.f, 210.f / std::to_string(fines).size());
        number(fines, {935, 336}, size);

        quad(Solid, {890, 247}, {212, 3}, {0.22f, 0.34f, 0.40f});
        icon(areDoorsOpen() ? openDoors : closedDoors, {890, 130}, {175, 175});
        if (isInspectorOnBoard())
            icon(inspector, {382, 245}, {105, 105});
    }
}

bool initMap(GLuint program)
{
    modeLocation = glGetUniformLocation(program, "mapMode");
    modelLocation = glGetUniformLocation(program, "model");
    colorLocation = glGetUniformLocation(program, "faceColor");
    digitLocation = glGetUniformLocation(program, "digit");
    bus = loadIcon("Resources/bus.png");
    digits = loadIcon("Resources/digits.png");
    openDoors = loadIcon("Resources/doors_open.png");
    closedDoors = loadIcon("Resources/doors_closed.png");
    inspector = loadIcon("Resources/inspector.png");
    if (!bus || !digits || !openDoors || !closedDoors || !inspector || getRoutePoints().empty())
        return false;

    initRouteStrip();
    glGenTextures(1, &mapTexture);
    glBindTexture(GL_TEXTURE_2D, mapTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mapTexture, 0);
    const bool ready = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return ready;
}

void renderMap(int windowWidth, int windowHeight)
{
    const GLboolean depth = glIsEnabled(GL_DEPTH_TEST);
    const GLboolean cull = glIsEnabled(GL_CULL_FACE);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, width, height);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glActiveTexture(GL_TEXTURE0);
    const GLfloat background[] = {0.09f, 0.22f, 0.28f, 1.f};
    glClearBufferfv(GL_COLOR, 0, background);

    glUniform1i(modeLocation, Solid);
    glUniform3fv(colorLocation, 1, glm::value_ptr(red));
    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(projection));
    glBindVertexArray(routeVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, routeVertexCount);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int i = 0; i < stationCount; ++i) {
        const auto station = mapPoint(stationPositions[i]);
        quad(Circle, station, {65, 65}, red);
        number(i, station, 62);
    }
    icon(bus, mapPoint(getBusPosition()), {110, 44});
    drawIndicators();

    glDisable(GL_BLEND);
    if (depth) glEnable(GL_DEPTH_TEST);
    if (cull) glEnable(GL_CULL_FACE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, windowWidth, windowHeight);
    glBindTexture(GL_TEXTURE_2D, mapTexture);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUniform1i(modeLocation, Scene);
}

void drawMapScreen(const glm::mat4& screen)
{
    auto model = glm::translate(screen, glm::vec3(0, 0, 0.050f));
    model = glm::scale(model, glm::vec3(0.64f, 0.36f, 0.004f));
    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
    glUniform1i(modeLocation, Screen);
    glBindTexture(GL_TEXTURE_2D, mapTexture);
    drawBoxFront();
    glBindTexture(GL_TEXTURE_2D, 0);
    glUniform1i(modeLocation, Scene);
}

void cleanupMap()
{
    glDeleteFramebuffers(1, &fbo);
    const GLuint textures[] = {mapTexture, bus, digits, openDoors, closedDoors, inspector};
    glDeleteTextures(6, textures);
    glDeleteBuffers(1, &routeVBO);
    glDeleteVertexArrays(1, &routeVAO);
}
