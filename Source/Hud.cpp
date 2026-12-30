#include "Hud.h"
#include "Box.h"
#include "Util.h"
#include <algorithm>

namespace {
    GLuint studentTexture;
    GLint overlayLocation, rectLocation, opacityLocation;
}

bool initHud(GLuint program)
{
    studentTexture = loadImageToTexture("Resources/student_info.png");
    if (!studentTexture)
        return false;

    glBindTexture(GL_TEXTURE_2D, studentTexture);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    overlayLocation = glGetUniformLocation(program, "isOverlay");
    rectLocation = glGetUniformLocation(program, "overlayRect");
    opacityLocation = glGetUniformLocation(program, "opacity");
    glUniform1i(glGetUniformLocation(program, "imageTexture"), 0);
    return true;
}

void drawStudentInfo(int width, int height)
{
    const float cardWidth = std::min(0.24f * width, 0.42f * height);
    const float cardHeight = cardWidth / 3.0f;
    const float margin = 0.02f * std::min(width, height);

    glUniform4f(rectLocation, -1.0f + 2 * margin / width, -1.0f + 2 * margin / height,
                2 * cardWidth / width, 2 * cardHeight / height);
    glUniform1i(overlayLocation, GL_TRUE);
    glUniform1f(opacityLocation, 0.75f);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, studentTexture);

    const GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    drawBoxFront();
    glDisable(GL_BLEND);
    if (depthWasEnabled)
        glEnable(GL_DEPTH_TEST);

    glBindTexture(GL_TEXTURE_2D, 0);
    glUniform1i(overlayLocation, GL_FALSE);
}

void cleanupHud()
{
    glDeleteTextures(1, &studentTexture);
}
