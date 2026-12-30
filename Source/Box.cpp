#include "Box.h"
#include <cstddef>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace {
    struct Vertex {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 uv;
    };

    GLuint vao, vbo;
    GLint modelLocation, normalLocation, colorLocation;
}

void initBox(GLuint program)
{
    const glm::vec3 A(-0.5f, -0.5f,  0.5f);
    const glm::vec3 B( 0.5f, -0.5f,  0.5f);
    const glm::vec3 C( 0.5f,  0.5f,  0.5f);
    const glm::vec3 D(-0.5f,  0.5f,  0.5f);
    const glm::vec3 E(-0.5f, -0.5f, -0.5f);
    const glm::vec3 F( 0.5f, -0.5f, -0.5f);
    const glm::vec3 G( 0.5f,  0.5f, -0.5f);
    const glm::vec3 H(-0.5f,  0.5f, -0.5f);

    const glm::vec3 positions[] = {
        A, B, C,  A, C, D,  // prednja
        B, F, G,  B, G, C,  // desna
        D, C, G,  D, G, H,  // gornja
        E, A, D,  E, D, H,  // lijeva
        E, F, B,  E, B, A,  // donja
        F, E, H,  F, H, G   // zadnja
    };

    const glm::vec3 normals[] = {
        {0, 0, 1}, {1, 0, 0}, {0, 1, 0},
        {-1, 0, 0}, {0, -1, 0}, {0, 0, -1}
    };
    // Dva trougla jedne strane pokrivaju cijelu teksturu.
    const glm::vec2 texCoords[] = {
        {0, 0}, {1, 0}, {1, 1}, {0, 0}, {1, 1}, {0, 1}
    };
    Vertex vertices[36];
    for (int i = 0; i < 36; ++i)
        vertices[i] = {positions[i], normals[i / 6], texCoords[i % 6]};

    modelLocation = glGetUniformLocation(program, "model");
    normalLocation = glGetUniformLocation(program, "normalMatrix");
    colorLocation = glGetUniformLocation(program, "faceColor");

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, normal)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, uv)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
}

static void prepareBox(const glm::mat4& model)
{
    const glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix3fv(normalLocation, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glBindVertexArray(vao);
}

void drawGroundPlane(glm::vec3 center, glm::vec2 size, glm::vec3 color)
{
    // Gornja strana jedinične kocke je na y = 0.5 i počinje od tjemena 12.
    center.y -= 0.5f;
    const auto model = glm::translate(glm::mat4(1.0f), center);
    prepareBox(glm::scale(model, glm::vec3(size.x, 1.0f, size.y)));
    glUniform3fv(colorLocation, 1, glm::value_ptr(color));
    glDrawArrays(GL_TRIANGLES, 12, 6);
}

void drawBox(const glm::mat4& parentModel, glm::vec3 center, glm::vec3 size, const FaceColors& colors, glm::vec3 rotationDegrees)
{
    glm::mat4 model = glm::translate(parentModel, center);
    model = glm::rotate(model, glm::radians(rotationDegrees.x), glm::vec3(1, 0, 0));
    model = glm::rotate(model, glm::radians(rotationDegrees.y), glm::vec3(0, 1, 0));
    model = glm::rotate(model, glm::radians(rotationDegrees.z), glm::vec3(0, 0, 1));
    model = glm::scale(model, size);

    prepareBox(model);
    // Uz GL_LESS gornja strana table ima prednost na ivici jednake dubine.
    for (int face : {2, 0, 1, 3, 4, 5}) {
        glUniform3fv(colorLocation, 1, glm::value_ptr(colors[face]));
        glDrawArrays(GL_TRIANGLES, face * 6, 6);
    }
}

void drawBox(const glm::mat4& parentModel, glm::vec3 center, glm::vec3 size, glm::vec3 color, glm::vec3 rotationDegrees)
{
    FaceColors colors;
    colors.fill(color);
    drawBox(parentModel, center, size, colors, rotationDegrees);
}

// Prednja strana kvadra služi i kao pravougaonik za 2D prikaz.
void drawBoxFront()
{
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void destroyBox()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
}
