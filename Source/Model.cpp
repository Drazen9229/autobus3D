#include "Model.h"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <glm/gtc/type_ptr.hpp>
#include <cstddef>
#include <iostream>

bool Model::load(GLuint program, const char* path)
{
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate |
        aiProcess_GenSmoothNormals | aiProcess_PreTransformVertices);
    if (!scene || !scene->HasMeshes()) {
        std::cerr << path << ": " << importer.GetErrorString() << '\n';
        return false;
    }

    struct Vertex { glm::vec3 position, normal; };
    std::vector<Vertex> vertices;
    for (unsigned i = 0; i < scene->mNumMeshes; ++i) {
        const aiMesh& mesh = *scene->mMeshes[i];
        if (!mesh.HasNormals()) continue;
        aiColor3D color(0.5f, 0.5f, 0.5f);
        scene->mMaterials[mesh.mMaterialIndex]->Get(AI_MATKEY_COLOR_DIFFUSE, color);
        const GLint first = static_cast<GLint>(vertices.size());
        for (unsigned j = 0; j < mesh.mNumFaces; ++j) {
            const aiFace& face = mesh.mFaces[j];
            if (face.mNumIndices != 3) continue;
            for (unsigned k = 0; k < 3; ++k) {
                const unsigned index = face.mIndices[k];
                const auto& p = mesh.mVertices[index];
                const auto& n = mesh.mNormals[index];
                vertices.push_back({{p.x, p.y, p.z}, {n.x, n.y, n.z}});
            }
        }
        parts.push_back({first, static_cast<GLsizei>(vertices.size()) - first,
                         {color.r, color.g, color.b}});
    }
    if (vertices.empty()) return false;

    modelLocation = glGetUniformLocation(program, "model");
    normalLocation = glGetUniformLocation(program, "normalMatrix");
    colorLocation = glGetUniformLocation(program, "faceColor");
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, normal)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    return true;
}

void Model::draw(const glm::mat4& model) const
{
    const glm::mat3 normal = glm::transpose(glm::inverse(glm::mat3(model)));
    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix3fv(normalLocation, 1, GL_FALSE, glm::value_ptr(normal));
    glBindVertexArray(vao);
    for (const auto& part : parts) {
        glUniform3fv(colorLocation, 1, glm::value_ptr(part.color));
        glDrawArrays(GL_TRIANGLES, part.first, part.count);
    }
}

void Model::cleanup()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    parts.clear();
}
