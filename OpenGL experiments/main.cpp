#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "Texture.h"

using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
void processInput(GLFWwindow* window,float& camX,float& camY,float deltaTime)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE)==GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
    float cameraSpeed = deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camY += cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camY -= cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camX -= cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camX += cameraSpeed;
}

int main()
{
    if (!glfwInit())
        return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window;
    window = glfwCreateWindow(800, 600, "Game", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float vertices[] = {
        0.5f, 0.5f, 0.0f, 1.0f, 1.0f,
        0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 
        -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 
        -0.5f, 0.5f, 0.0f, 0.0f, 1.0f
    };
    unsigned int indices[] = {
        0,1,3,
        1,2,3
    };

	float camX = 0.0f;
	float camY = 0.0f;
	float deltaTime = 0.0f;
	float lastFrame = 0.0f;

	ShaderClass shaderProgram(
        "D:\\Proiecte\\OpenGL experiments\\OpenGL experiments\\default.vert",
        "D:\\Proiecte\\OpenGL experiments\\OpenGL experiments\\default.frag"
    );

	VAO VAO1;
	VAO1.Bind();

	VBO VBO1(vertices, sizeof(vertices));
	EBO EBO1(indices, sizeof(indices));

    VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 5 * sizeof(float), (void*)0);
    VAO1.LinkAttrib(VBO1, 1, 2, GL_FLOAT, 5 * sizeof(float), (void*)(3*sizeof(float)));
	VAO1.Unbind();
	VBO1.Unbind();
	EBO1.Unbind();

	Texture tileTexture("D:\\Proiecte\\Resurse\\tile2.png", "diffuse", 0, GL_RGBA, GL_UNSIGNED_BYTE);
	tileTexture.texUnit(shaderProgram, "tex0", 0);
    Texture playerTexture("D:\\Proiecte\\Resurse\\mario.png", "diffuse", 0, GL_RGBA, GL_UNSIGNED_BYTE);
    playerTexture.texUnit(shaderProgram, "tex1", 0);

	GLint offsetLocation = glGetUniformLocation(shaderProgram.ID, "uOffset");
	GLint scaleLocation = glGetUniformLocation(shaderProgram.ID, "uScale");
    const int mapsize = 20;
	const float ndcMargin = 1.0f;

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window,camX,camY,deltaTime);
        int fbw, fbh;
		glfwGetFramebufferSize(window, &fbw, &fbh);
		(void)fbw; (void)fbh;

		if (fbh == 0) fbh = 1;

        shaderProgram.Activate();
		tileTexture.Bind();

        float aspectRatio = static_cast<float>(fbw) / static_cast<float>(fbh);
        float scaleY = (4.0f * ndcMargin) / static_cast<float>(mapsize - 1);
        float scaleX = scaleY / aspectRatio;
        glUniform2f(scaleLocation, scaleX, scaleY);

        const float tileCenterSpacingX = 0.5f * scaleX;
        const float tileCenterSpacingY = 0.25f * scaleY;
        const float tileHalfWidth = 0.5f * scaleX;
        const float tileHalfHeight = 0.25f * scaleY;

        const float mapMinCenterY = 0.0f;
        const float mapMaxCenterY = 2.0f * (mapsize - 1) * tileCenterSpacingY;
        const float centerOffsetY = -camY;
        const float centerOffsetX = -camX;

        const float visibleMinX = -1.0f - tileCenterSpacingX;
        const float visibleMaxX = 1.0f + tileCenterSpacingX;
        const float visibleMinY = -1.0f - tileHalfHeight;
        const float visibleMaxY = 1.0f + tileHalfHeight;

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        VAO1.Bind();

        float dMinF = (visibleMinX - centerOffsetX) / tileCenterSpacingX;
        float dMaxF = (visibleMaxX - centerOffsetX) / tileCenterSpacingX;
        float sMinF = (centerOffsetY - visibleMaxY) / tileCenterSpacingY;
        float sMaxF = (centerOffsetY - visibleMinY) / tileCenterSpacingY;

        int dMin = static_cast<int>(floorf(dMinF));
        int dMax = static_cast<int>(ceilf(dMaxF));
        int sMin = static_cast<int>(floorf(sMinF));
        int sMax = static_cast<int>(ceilf(sMaxF));

        for (int s = sMin; s <= sMax; ++s)
        {
            for (int d = dMin; d <= dMax; ++d)
            {

                if (((s + d) & 1) != 0) continue;
                int x = (s + d) / 2;
                int y = (s - d) / 2;
                if (x < -mapsize || x >= 2*mapsize || y < -mapsize || y >= 2*mapsize) continue;
                float finalOffsetX = (static_cast<float>(x) - static_cast<float>(y)) * tileCenterSpacingX + centerOffsetX;
                float finalOffsetY = centerOffsetY - (static_cast<float>(x) + static_cast<float>(y)) * tileCenterSpacingY;

                if (finalOffsetY + tileHalfHeight < visibleMinY || finalOffsetY - tileHalfHeight > visibleMaxY)
                    continue;
                glUniform2f(offsetLocation, finalOffsetX, finalOffsetY);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
			}
        }

        playerTexture.Bind();
		glUniform2f(offsetLocation, 0, 0);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
	tileTexture.Delete();
	VAO1.Delete();
    VBO1.Delete();
	EBO1.Delete();
	shaderProgram.Delete();
    glfwTerminate();
    return 0;
}