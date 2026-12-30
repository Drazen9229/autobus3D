#include "Cabin.h"
#include "Box.h"
#include "Map.h"
#include <glm/gtc/matrix_transform.hpp>

static glm::mat4 makeScreenTransform()
{
    glm::mat4 screen = glm::translate(glm::mat4(1.f), glm::vec3(-0.055f, 1.15f, -1.13f));
    screen = glm::rotate(screen, glm::radians(-18.0f), glm::vec3(0, 1, 0));
    screen = glm::rotate(screen, glm::radians(-15.0f), glm::vec3(1, 0, 0));
    return screen;
}

static const glm::mat4 screen = makeScreenTransform();

void initScreenLight(GLuint program)
{
    const glm::vec3 center = screen * glm::vec4(0, 0, 0.052f, 1);
    glUniform3fv(glGetUniformLocation(program, "screenPosition"), 1, &center.x);
    glUniform3fv(glGetUniformLocation(program, "screenDirection"), 1, &screen[2].x);
}

static void drawDashboard(const glm::mat4& cabin)
{
    const glm::vec3 body(0.14f, 0.19f, 0.24f);
    const glm::vec3 top(0.24f, 0.31f, 0.36f);
    const glm::vec3 dark(0.055f, 0.08f, 0.11f);
    const glm::vec3 trim(0.48f, 0.57f, 0.61f);

    // Gornja površina je na y = 0.94. Desno ostaje slobodan prolaz.
    drawBox(cabin, {-0.41f, 0.43f, -1.23f}, {1.62f, 0.86f, 0.74f}, body);
    drawBox(cabin, {-0.41f, 0.90f, -1.19f}, {1.70f, 0.08f, 0.70f}, top);
    drawBox(cabin, {-0.41f, 0.85f, -0.84f}, {1.70f, 0.02f, 0.02f}, dark);

    // Ventilaciona rešetka lijevo od budućeg volana.
    drawBox(cabin, {-0.99f, 0.99f, -1.13f}, {0.32f, 0.10f, 0.14f}, dark);
    for (int i = 0; i < 3; ++i)
        drawBox(cabin, {-0.99f, 0.966f + i * 0.024f, -1.055f}, {0.28f, 0.006f, 0.01f}, trim);

    // Kućište, okvir i ekran imaju zajednički centar i nagib prema vozaču.
    drawBox(screen, {0, 0, 0}, {0.72f, 0.44f, 0.08f}, body);
    drawBox(screen, {0, 0, 0.044f}, {0.70f, 0.42f, 0.008f}, dark);
    drawMapScreen(screen);
}

static glm::mat4 doorTransform(float side, float opening)
{
    const glm::vec3 hinge(1.34f, 0.f, -0.45f + side * 0.62f);
    auto door = glm::translate(glm::mat4(1.f), hinge);
    door = glm::rotate(door, glm::radians(side * 90.f * opening), glm::vec3(0, 1, 0));
    return glm::translate(door, glm::vec3(0, 0, -side * 0.31f));
}

static void drawDoors(float opening)
{
    const glm::mat4 cabin(1.f);
    const glm::vec3 frame(0.11f, 0.15f, 0.19f);
    const glm::vec3 panel(0.24f, 0.34f, 0.41f);

    for (float side : {-1.f, 1.f}) {
        drawBox(cabin, {1.34f, 1.f, -0.45f + side * 0.635f}, {0.10f, 2.f, 0.03f}, frame);
        const auto door = doorTransform(side, opening);
        for (float edge : {-1.f, 1.f})
            drawBox(door, {0, 1.01f, edge * 0.28f}, {0.052f, 1.98f, 0.06f}, frame);

        drawBox(door, {0, 1.95f, 0}, {0.052f, 0.10f, 0.50f}, frame);
        drawBox(door, {0, 0.41f, 0}, {0.052f, 0.78f, 0.50f}, panel);
    }
}

void drawCabin(float opening)
{
    const glm::mat4 cabin(1.0f);
    const glm::vec3 floorColor(0.18f, 0.22f, 0.26f);
    const glm::vec3 ceiling(0.81f, 0.84f, 0.84f);
    const glm::vec3 panel(0.32f, 0.40f, 0.46f);
    const glm::vec3 frame(0.10f, 0.14f, 0.18f);
    const glm::vec3 yellow(1.00f, 0.72f, 0.16f);

    // Pod je na y = 0, plafon na y = 2.25. Vozač gleda prema -Z.
    drawBox(cabin, {0, -0.05f, 2.3f}, {2.8f, 0.1f, 8.0f}, floorColor);
    drawBox(cabin, {0,  2.30f, 2.3f}, {2.8f, 0.1f, 8.0f}, ceiling);
    drawBox(cabin, {0, 1.125f, 6.25f}, {2.8f, 2.25f, 0.1f}, panel);

    // Prednji zid ispod i iznad buduće šoferšajbne.
    drawBox(cabin, {0, 0.45f, -1.65f}, {2.8f, 0.9f, 0.1f}, panel);
    drawBox(cabin, {0, 0.93f, -1.62f}, {2.6f, 0.06f, 0.16f}, frame);
    drawBox(cabin, {0, 2.125f, -1.65f}, {2.8f, 0.25f, 0.1f}, frame);

    // Prednji stubovi i uzdužne obloge uz plafon.
    for (float side : {-1.0f, 1.0f}) {
        drawBox(cabin, {side * 1.32f, 1.125f, -1.53f}, {0.16f, 2.25f, 0.14f}, frame);
        drawBox(cabin, {side * 1.27f, 2.13f, 2.37f}, {0.26f, 0.24f, 7.66f}, panel);
        drawBox(cabin, {side * 1.14f, 2.01f, 2.37f}, {0.04f, 0.04f, 7.66f}, frame);
    }

    // Lijevi zid s otvorom za bočni prozor vozača.
    drawBox(cabin, {-1.35f, 0.45f, -0.48f}, {0.1f, 0.9f, 1.96f}, panel);
    drawBox(cabin, {-1.32f, 0.93f, -0.48f}, {0.16f, 0.06f, 1.96f}, frame);
    drawBox(cabin, {-1.35f, 1.125f, 3.35f}, {0.1f, 2.25f, 5.7f}, panel);

    // Desno ostavljamo prolaz od z = -1.1 do z = 0.2 za vrata.
    drawBox(cabin, {1.35f, 1.125f, -1.28f}, {0.1f, 2.25f, 0.36f}, panel);
    drawBox(cabin, {1.35f, 1.125f, 3.2f}, {0.1f, 2.25f, 6.0f}, panel);
    drawBox(cabin, {1.26f, 0.005f, -0.45f}, {0.08f, 0.01f, 1.3f}, yellow);

    drawDashboard(cabin);
    drawDoors(opening);
}

void drawGlass(GLint opacityLocation, float opening)
{
    const GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);
    glEnable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    const glm::vec3 glass(0.08f, 0.23f, 0.30f);
    glUniform1f(opacityLocation, 0.22f);
    drawBox(glm::mat4(1.0f), {0, 1.48f, -1.63f}, {2.62f, 1.08f, 0.02f}, glass);

    for (float side : {-1.f, 1.f}) {
        const auto door = doorTransform(side, opening);
        drawBox(door, {0, 1.35f, 0}, {0.016f, 1.10f, 0.50f}, glass);
    }

    glUniform1f(opacityLocation, 1.0f);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    if (!cullWasEnabled)
        glDisable(GL_CULL_FACE);
}
