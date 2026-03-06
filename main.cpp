#if defined (__APPLE__)
#define GLFW_INCLUDE_GLCOREARB
#define GL_SILENCE_DEPRECATION
#else
#define GLEW_STATIC
#include <GL/glew.h>
#endif
#include <glm/gtx/euler_angles.hpp>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Window.h"
#include "Shader.hpp"
#include "Camera.hpp"
#include "Model3D.hpp"
#include "Skybox.hpp"

#include <iostream>
#include <vector>

//window
gps::Window myWindow;
const unsigned int SCREEN_WIDTH = 1024, SCREEN_HEIGHT = 768;

glm::mat4 model, view, projection;
glm::mat3 normalMatrix;

//light parameters
glm::vec3 lightDir, lightColor;
glm::mat4 lightRotation;
GLfloat lightAngle = 0.0f;

GLint modelLoc, viewLoc, projectionLoc, normalMatrixLoc, lightDirLoc, lightColorLoc;

//camera
glm::vec3 initialCameraPosition(0.0f, 2.0f, 6.0f);
glm::vec3 initialCameraTarget(0.0f, 1.5f, 0.0f);
glm::vec3 initialCameraUp(0.0f, 1.0f, 0.0f);

gps::Camera myCamera(initialCameraPosition, initialCameraTarget, initialCameraUp);
GLfloat cameraSpeed = 0.5f;
GLboolean pressedKeys[1024];

//models
gps::Model3D scene, screenQuad, lightCube1, lightCube2, balloon, raindrop;
gps::Skybox skybox;

//shaders
gps::Shader basicShader, skyboxShader, shadowShader, screenQuadShader, lightCubeShader;

//shadow map
const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;
GLuint depthMapFBO, depthMapTexture;
float near_plane = 0.1f, far_plane = 70.0f;
glm::mat4 lightSpaceMatrix;
bool showDepthMap = false;

//point lights
glm::vec3 pointLightPos(-15.3f, 1.4839f, -6.4227f), pointLightColor(1.0f);
glm::vec3 pointLightPos1(-2.65f, 1.18f, 3.66f), pointLightColor1(1.0f, 0.0f, 1.0f);
glm::vec3 pointLightPos2(-1.58f, 1.09f, 3.64f), pointLightColor2(1.0f, 1.0f, 0.0f);
glm::vec3 pointLightPos3(-12.61f, 1.15f, 12.50f), pointLightColor3(1.0f, 0.5f, 0.0f);
bool pointLightFlag = true;

//far stg
glm::vec3 jeepSpotPos1(
    -4.991f,  
    0.4516f,  
    -(-7.585f) 
);

//far dr
glm::vec3 jeepSpotPos2(
    -4.592f,
    0.4525f,
    -(-7.745f)
);

glm::vec3 jeepSpotDir1 = glm::normalize(glm::vec3(0.0f, -0.1f, 1.0f));
glm::vec3 jeepSpotDir2 = glm::normalize(glm::vec3(0.0f, -0.1f, 1.0f));

glm::vec3 jeepSpotColor(1.0f, 0.95f, 0.8f);
bool jeepHeadlightsOn = false;

//fog
float alpha = 0.85f;
bool fogFlag = true;
float fogDensity = 0.02f;

//rain
bool isRaining = false;
struct Rain {
    glm::vec3 position;
    glm::vec3 velocity;
};
std::vector<Rain> raindrops;

void initRain() {
    raindrops.clear();
    for (int i = 0; i < 500; i++) {
        Rain raindrop;
        raindrop.position = glm::vec3((rand() % 100) - 50.0f, 15.0f + (rand() % 5), (rand() % 100) - 50.0f);
        raindrop.velocity = glm::vec3(-0.02f, -0.3f, 0.01f);
        raindrops.push_back(raindrop);
    }
}

void updateRain() {
    for (size_t i = 0; i < raindrops.size(); i++) {
        raindrops[i].position += raindrops[i].velocity;
        if (raindrops[i].position.y < -1.0f) {
            raindrops[i].position = glm::vec3((rand() % 100) - 50.0f, 15.0f + (rand() % 5), (rand() % 100) - 50.0f);
        }
    }
}

GLint isNight = 0;
glm::vec3 balloonPosition(-6.32f, 5.0f, 1.49f);

float lastFrameTime = 0.0f;
bool inTour = false;
bool captureMouse = true;
bool smoothShading = true;

float getDeltaTime() {
    float currentFrameTime = static_cast<float>(glfwGetTime());
    float deltaTime = currentFrameTime - lastFrameTime;
    lastFrameTime = currentFrameTime;
    return deltaTime;
}

//tour waypoints
struct Waypoint {
    glm::vec3 position;
    glm::vec3 target;
};

std::vector<Waypoint> tourPath = {
    {{15.0f, 6.0f, -2.0f}, {0.0f, 2.0f, 0.0f}},
    {{12.0f, 5.5f, 3.0f}, {0.0f, 2.0f, 0.0f}},
    {{8.0f, 4.0f, 10.0f}, {-2.0f, 2.0f, -1.0f}},
    {{-2.0f, 5.0f, 12.0f}, {-5.0f, 2.0f, -2.0f}},
    {{-10.0f, 5.0f, 11.0f}, {2.0f, 3.0f, -1.5f}},
    {{-12.0f, 3.5f, 6.0f}, {0.0f, 2.0f, 0.0f}},
    {{-16.0f, 2.0f, -5.0f}, {0.0f, 2.0f, 0.0f}},
    {{-12.0f, 1.5f, -10.0f}, {0.0f, 2.0f, 0.0f}},
    {{-10.0f, 1.5f, -12.0f}, {0.0f, 2.0f, 0.0f}},
    {{-3.0f, 2.5f, -10.0f}, {0.0f, 2.0f, 0.0f}},
    {{15.0f, 6.0f, -2.0f}, {0.0f, 2.0f, 0.0f}}
};


glm::vec3 interpolate(glm::vec3 start, glm::vec3 end, float t) {
    return start * (1.0f - t) + end * t;
}

void resetCamera() {
    myCamera.setCameraPosition(initialCameraPosition);
    myCamera.setCameraTarget(initialCameraTarget);
    view = myCamera.getViewMatrix();
    basicShader.useShaderProgram();
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

bool checkCollision(glm::vec3 newPos) {
    const float minHeight = 1.5f;
    if (newPos.y < minHeight) return true;

    glm::vec3 jeepPos(-4.8f, 0.0f, 7.66f);
    float distToJeep = glm::length(glm::vec2(newPos.x - jeepPos.x, newPos.z - jeepPos.z));
    if (distToJeep < 3.0f && newPos.y < 3.0f) return true;

    return false;
}

GLenum glCheckError_(const char* file, int line) {
    GLenum errorCode;
    while ((errorCode = glGetError()) != GL_NO_ERROR) {
        std::string error;
        switch (errorCode) {
        case GL_INVALID_ENUM: error = "INVALID_ENUM"; break;
        case GL_INVALID_VALUE: error = "INVALID_VALUE"; break;
        case GL_INVALID_OPERATION: error = "INVALID_OPERATION"; break;
        case GL_OUT_OF_MEMORY: error = "OUT_OF_MEMORY"; break;
        case GL_INVALID_FRAMEBUFFER_OPERATION: error = "INVALID_FRAMEBUFFER_OPERATION"; break;
        }
        std::cout << error << " | " << file << " (" << line << ")" << std::endl;
    }
    return errorCode;
}
#define glCheckError() glCheckError_(__FILE__, __LINE__)

void windowResizeCallback(GLFWwindow* window, int width, int height) {
    fprintf(stdout, "Window resized! New width: %d, height: %d\n", width, height);
    glViewport(0, 0, width, height);
    myWindow.setWindowDimensions({ width, height });
    projection = glm::perspective(glm::radians(45.0f), width / (float)height, 0.1f, 70.0f);
    basicShader.useShaderProgram();
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
}


void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    if (!captureMouse) return;

    if (pressedKeys[GLFW_KEY_LEFT] || pressedKeys[GLFW_KEY_RIGHT] ||
        pressedKeys[GLFW_KEY_UP] || pressedKeys[GLFW_KEY_DOWN]) {
        return;
    }

    static double lastX = 0.0, lastY = 0.0;
    static bool firstMouse = true;
    const float sensitivity = 0.10f;

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    double xoffset = xpos - lastX;
    double yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    myCamera.rotate(yoffset * sensitivity, xoffset * sensitivity);

    view = myCamera.getViewMatrix();
    basicShader.useShaderProgram();
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}


void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }

    if (key == GLFW_KEY_H && action == GLFW_PRESS) {
        jeepHeadlightsOn = !jeepHeadlightsOn;
        std::cout << (jeepHeadlightsOn ? "Jeep headlights: ON" : "Jeep headlights: OFF") << std::endl;
    }

    if (key == GLFW_KEY_L && action == GLFW_PRESS) {
        pointLightFlag = !pointLightFlag;
        if (!pointLightFlag) {
            pointLightColor = pointLightColor1 = pointLightColor2 = pointLightColor3 = glm::vec3(0.0f);
            std::cout << "Point lights: OFF" << std::endl;
        }
        else {
            pointLightColor = glm::vec3(1.0f);
            pointLightColor1 = glm::vec3(1.50f, 0.0f, 1.0f);
            pointLightColor2 = glm::vec3(1.0f, 1.0f, 0.0f);
            pointLightColor3 = glm::vec3(1.0f, 0.5f, 0.0f);
            std::cout << "Point lights: ON" << std::endl;
        }
    }
    if (key == GLFW_KEY_F && action == GLFW_PRESS) {
        fogFlag = !fogFlag;
        fogDensity = fogFlag ? 0.02f : 0.0f;
        std::cout << (fogFlag ? "Fog: ON" : "Fog: OFF") << std::endl;
    }
    if (key == GLFW_KEY_0 && action == GLFW_PRESS) {
        inTour = !inTour;
        std::cout << (inTour ? "Camera tour: STARTED" : "Camera tour: STOPPED") << std::endl;
        if (!inTour) resetCamera();
    }
    if (key == GLFW_KEY_M && action == GLFW_PRESS) {
        showDepthMap = !showDepthMap;
        std::cout << (showDepthMap ? "Depth map view: ON" : "Depth map view: OFF") << std::endl;
    }
    if (key == GLFW_KEY_N && action == GLFW_PRESS) {
        isNight = (isNight == 0) ? 1 : 0;
        std::vector<const GLchar*> faces;
        if (isNight == 0) {
            faces = { "skybox/posx.tga", "skybox/negx.tga", "skybox/posy.tga", "skybox/negy.tga", "skybox/posz.tga", "skybox/negz.tga" };
            std::cout << "Switched to DAY mode" << std::endl;
        }
        else {
            faces = { "skybox/night_right.tga", "skybox/night_left.tga", "skybox/night_top.tga", "skybox/night_bottom.tga", "skybox/night_back.tga", "skybox/night_front.tga" };
            std::cout << "Switched to NIGHT mode" << std::endl;
        }
        skybox.Load(faces);
    }
    if (key == GLFW_KEY_P && action == GLFW_PRESS) {
        isRaining = !isRaining;
        std::cout << (isRaining ? "Rain: ON" : "Rain: OFF") << std::endl;
    }
    if (key == GLFW_KEY_C && action == GLFW_PRESS) {
        glm::vec3 pos = myCamera.getCameraPosition();
        printf("Camera: x=%.2f, y=%.2f, z=%.2f\n", pos.x, pos.y, pos.z);
    }
    if (key == GLFW_KEY_TAB && action == GLFW_PRESS) {
        captureMouse = !captureMouse;
        glfwSetInputMode(window, GLFW_CURSOR, captureMouse ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
        std::cout << (captureMouse ? "Mouse: CAPTURED" : "Mouse: FREE") << std::endl;
    }
    if (key >= 0 && key < 1024) {
        if (action == GLFW_PRESS)
            pressedKeys[key] = true;
        else if (action == GLFW_RELEASE)
            pressedKeys[key] = false;
    }

}

void initOpenGLWindow() {
    myWindow.Create(SCREEN_WIDTH, SCREEN_HEIGHT, "OpenGL Graphics Project");
}

void initOpenGLState() {
    glClearColor(0.7f, 0.7f, 0.7f, 1.0f);
    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    glEnable(GL_FRAMEBUFFER_SRGB);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glShadeModel(GL_SMOOTH);
}

void initModels() {
    try {
        std::cout << "Loading main scene..." << std::endl;
        scene.LoadModel("models/peisaj/PEISAJpadure.obj");
        std::cout << "Scene loaded!" << std::endl;

        std::cout << "Loading balloon..." << std::endl;
        balloon.LoadModel("models/balloon/balloon.obj");
        std::cout << "Balloon loaded!" << std::endl;

        std::cout << "Loading raindrop..." << std::endl;
        raindrop.LoadModel("models/rain/drop.obj");
        std::cout << "Raindrop loaded!" << std::endl;

        std::cout << "Loading cubes..." << std::endl;
        lightCube1.LoadModel("models/cube/cube.obj");
        lightCube2.LoadModel("models/cube/cube.obj");
        std::cout << "Cubes loaded!" << std::endl;

        std::cout << "Loading quad..." << std::endl;
        screenQuad.LoadModel("models/quad/quad.obj");
        std::cout << "Quad loaded!" << std::endl;

        std::cout << "\nAll models loaded successfully! \n" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "ERROR loading models: " << e.what() << std::endl;
        throw;
    }
}

void initShaders() {
    basicShader.loadShader("shaders/basic.vert", "shaders/basic.frag");
    skyboxShader.loadShader("shaders/skybox.vert", "shaders/skybox.frag");
    shadowShader.loadShader("shaders/shadow.vert", "shaders/shadow.frag");
    screenQuadShader.loadShader("shaders/screenQuad.vert", "shaders/screenQuad.frag");
    lightCubeShader.loadShader("shaders/lightCube.vert", "shaders/lightCube.frag");
}

void initSkybox(bool isNightTime) {
    std::vector<const GLchar*> faces;
    if (!isNightTime) {
        faces = { "skybox/posx.tga", "skybox/negx.tga", "skybox/posy.tga", "skybox/negy.tga", "skybox/posz.tga", "skybox/negz.tga" };
    }
    else {
        faces = { "skybox/night_right.tga", "skybox/night_left.tga", "skybox/night_top.tga", "skybox/night_bottom.tga", "skybox/night_back.tga", "skybox/night_front.tga" };
    }
    skybox.Load(faces);
}

void initFBO() {
    glGenFramebuffers(1, &depthMapFBO);

    glGenTextures(1, &depthMapTexture);
    glBindTexture(GL_TEXTURE_2D, depthMapTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
        SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
        GL_TEXTURE_2D, depthMapTexture, 0);

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cout << "ERROR: Framebuffer not complete!" << std::endl;
    }
    else {
        std::cout << "✓ Shadow framebuffer initialized successfully!" << std::endl;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void initUniforms() {
    basicShader.useShaderProgram();
    model = glm::mat4(1.0f);
    modelLoc = glGetUniformLocation(basicShader.shaderProgram, "model");
    view = myCamera.getViewMatrix();
    viewLoc = glGetUniformLocation(basicShader.shaderProgram, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    normalMatrixLoc = glGetUniformLocation(basicShader.shaderProgram, "normalMatrix");
    projection = glm::perspective(glm::radians(45.0f), (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT, 0.1f, 70.0f);
    projectionLoc = glGetUniformLocation(basicShader.shaderProgram, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    lightDir = glm::vec3(4.0f, 4.0f, -9.0f);
    lightDirLoc = glGetUniformLocation(basicShader.shaderProgram, "lightDir");
    lightRotation = glm::rotate(glm::mat4(1.0f), glm::radians(lightAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(lightRotation)) * lightDir));
    lightColor = glm::vec3(1.0f);
    lightColorLoc = glGetUniformLocation(basicShader.shaderProgram, "lightColor");
    glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));

    lightCubeShader.useShaderProgram();
    glUniformMatrix4fv(glGetUniformLocation(lightCubeShader.shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
}

void setWindowCallbacks() {
    glfwSetInputMode(myWindow.getWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetWindowSizeCallback(myWindow.getWindow(), windowResizeCallback);
    glfwSetKeyCallback(myWindow.getWindow(), keyboardCallback);
    glfwSetCursorPosCallback(myWindow.getWindow(), mouseCallback);
}

void processMovement() {
    float deltaTime = getDeltaTime();
    float moveSpeed = cameraSpeed;
    float rotationSpeed = cameraSpeed * deltaTime * 100.0f;

    glm::vec3 oldPos = myCamera.getCameraPosition();
    glm::vec3 newPos = oldPos;

   
    if (pressedKeys[GLFW_KEY_W]) {
        myCamera.move(gps::MOVE_FORWARD, moveSpeed);
        newPos = myCamera.getCameraPosition();
        if (checkCollision(newPos))
            myCamera.setCameraPosition(oldPos);
    }

    if (pressedKeys[GLFW_KEY_S]) {
        myCamera.move(gps::MOVE_BACKWARD, moveSpeed);
        newPos = myCamera.getCameraPosition();
        if (checkCollision(newPos))
            myCamera.setCameraPosition(oldPos);
    }

    if (pressedKeys[GLFW_KEY_A]) {
        myCamera.move(gps::MOVE_RIGHT, moveSpeed);
        newPos = myCamera.getCameraPosition();
        if (checkCollision(newPos))
            myCamera.setCameraPosition(oldPos);
    }

    if (pressedKeys[GLFW_KEY_D]) {
        myCamera.move(gps::MOVE_LEFT, moveSpeed);
        newPos = myCamera.getCameraPosition();
        if (checkCollision(newPos))
            myCamera.setCameraPosition(oldPos);
    }

    if (pressedKeys[GLFW_KEY_E]) {
        glm::vec3 oldPos = myCamera.getCameraPosition();
        myCamera.move(gps::MOVE_UP, cameraSpeed);
        glm::vec3 newPos = myCamera.getCameraPosition();
        if (checkCollision(newPos)) {
            myCamera.setCameraPosition(oldPos);
        }

        view = myCamera.getViewMatrix();
        basicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    }

    if (pressedKeys[GLFW_KEY_R]) {
        glm::vec3 oldPos = myCamera.getCameraPosition();
        myCamera.move(gps::MOVE_DOWN, cameraSpeed);
        glm::vec3 newPos = myCamera.getCameraPosition();
        if (checkCollision(newPos)) {
            myCamera.setCameraPosition(oldPos);
        }

        view = myCamera.getViewMatrix();
        basicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    }


    if (pressedKeys[GLFW_KEY_RIGHT]) {
        myCamera.rotate(0.0f, -rotationSpeed);
    }

    if (pressedKeys[GLFW_KEY_LEFT]) {
        myCamera.rotate(0.0f, rotationSpeed);
    }

    if (pressedKeys[GLFW_KEY_UP]) {
        myCamera.rotate(-rotationSpeed, 0.0f);
    }

    if (pressedKeys[GLFW_KEY_DOWN]) {
        myCamera.rotate(rotationSpeed, 0.0f);
    }

    
    if (pressedKeys[GLFW_KEY_1])
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    if (pressedKeys[GLFW_KEY_2])
        glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);

    if (pressedKeys[GLFW_KEY_3])
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    if (pressedKeys[GLFW_KEY_4]) {
        smoothShading = !smoothShading;

        if (smoothShading) {
            glShadeModel(GL_SMOOTH);
            std::cout << "Smooth shading: ON" << std::endl;
        }
        else {
            glShadeModel(GL_FLAT);
            std::cout << "Flat shading: ON" << std::endl;
        }

        pressedKeys[GLFW_KEY_4] = false;
    }

    
    if (pressedKeys[GLFW_KEY_5]) {
        lightAngle -= 1.0f;
    }

    if (pressedKeys[GLFW_KEY_6]) {
        lightAngle += 1.0f;
    }

    if (pressedKeys[GLFW_KEY_5] || pressedKeys[GLFW_KEY_6]) {
        lightRotation = glm::rotate(glm::mat4(1.0f),
            glm::radians(lightAngle),
            glm::vec3(0.0f, 1.0f, 0.0f));

        glm::vec3 rotatedLight =
            glm::inverseTranspose(glm::mat3(lightRotation)) * lightDir;

        basicShader.useShaderProgram();
        glUniform3fv(lightDirLoc, 1, glm::value_ptr(rotatedLight));
    }

    
    if (fogFlag) {
        if (pressedKeys[GLFW_KEY_7])
            fogDensity = glm::min(fogDensity + 0.001f, 1.0f);

        if (pressedKeys[GLFW_KEY_8])
            fogDensity = glm::max(fogDensity - 0.001f, 0.0f);
    }

    
    view = myCamera.getViewMatrix();
    basicShader.useShaderProgram();
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    normalMatrix = glm::mat3(glm::inverseTranspose(view * model));

}


glm::mat4 computeLightSpaceTrMatrix() {
    glm::vec3 lightPos = glm::inverseTranspose(glm::mat3(lightRotation)) * lightDir;
    lightPos = glm::normalize(lightPos) * 25.0f;

    glm::mat4 lightView = glm::lookAt(
        lightPos,
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    glm::mat4 lightProjection = glm::ortho(
        -50.0f, 50.0f,
        -50.0f, 50.0f,
        0.1f, 100.0f
    );

    return lightProjection * lightView;
}


void updateBalloon(float deltaTime) {
    static float angle = 0.0f;
    angle += deltaTime * 5.0f; 
    balloonPosition.x = 6.0f * cos(angle);
    balloonPosition.z = 6.0f * sin(angle);
    balloonPosition.y = 5.0f + 3.0f * sin(angle * 3.0f); 
}

void renderBalloon(gps::Shader shader, bool depthPass) {
    shader.useShaderProgram();

    glm::mat4 balloonModel = glm::translate(glm::mat4(1.0f), balloonPosition);
    balloonModel = glm::scale(balloonModel, glm::vec3(0.5f));

    GLint modelLocBalloon = glGetUniformLocation(shader.shaderProgram, "model");
    glUniformMatrix4fv(modelLocBalloon, 1, GL_FALSE, glm::value_ptr(balloonModel));

    if (!depthPass) {
        glm::mat3 normalMatrixBalloon = glm::mat3(glm::inverseTranspose(view * balloonModel));
        GLint normalMatrixLocBalloon = glGetUniformLocation(shader.shaderProgram, "normalMatrix");
        glUniformMatrix3fv(normalMatrixLocBalloon, 1, GL_FALSE, glm::value_ptr(normalMatrixBalloon));
    }

    balloon.Draw(shader);
}


void renderRain(gps::Shader shader) {
    shader.useShaderProgram();
    for (size_t i = 0; i < raindrops.size(); i++) {
        glm::mat4 rainModel = glm::scale(glm::translate(glm::mat4(1.0f), raindrops[i].position), glm::vec3(0.2f, 0.8f, 0.2f));
        glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(rainModel));
        raindrop.Draw(shader);
    }
}


void renderHeadlights() {
    if (!jeepHeadlightsOn) return;

    lightCubeShader.useShaderProgram();
    glUniformMatrix4fv(glGetUniformLocation(lightCubeShader.shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(lightCubeShader.shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

    glm::mat4 headlightModel1 = glm::scale(
        glm::translate(glm::mat4(1.0f), jeepSpotPos1),
        glm::vec3(0.03f, 0.02f, 0.03f)  
    );
    glUniformMatrix4fv(glGetUniformLocation(lightCubeShader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(headlightModel1));
    glUniform3fv(glGetUniformLocation(lightCubeShader.shaderProgram, "emissiveColor"), 1, glm::value_ptr(jeepSpotColor));
    glUniform1i(glGetUniformLocation(lightCubeShader.shaderProgram, "isHeadlight"), 1);
    lightCube1.Draw(lightCubeShader);

    glm::mat4 headlightModel2 = glm::scale(
        glm::translate(glm::mat4(1.0f), jeepSpotPos2),
        glm::vec3(0.03f, 0.02f, 0.03f)
    );
    glUniformMatrix4fv(glGetUniformLocation(lightCubeShader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(headlightModel2));
    glUniform3fv(glGetUniformLocation(lightCubeShader.shaderProgram, "emissiveColor"), 1, glm::value_ptr(jeepSpotColor));
    glUniform1i(glGetUniformLocation(lightCubeShader.shaderProgram, "isHeadlight"), 1);
    lightCube2.Draw(lightCubeShader);

    glUniform1i(glGetUniformLocation(lightCubeShader.shaderProgram, "isHeadlight"), 0);
}



void renderScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    view = myCamera.getViewMatrix();
    basicShader.useShaderProgram();

    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glm::mat3 nm = glm::mat3(glm::inverseTranspose(view * model));
    glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(nm));

    glUniform1f(glGetUniformLocation(basicShader.shaderProgram, "fogDensity"), fogDensity);
    glUniform1i(glGetUniformLocation(basicShader.shaderProgram, "isNight"), isNight);

    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "pointLightPos"), 1, glm::value_ptr(pointLightPos));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "pointLightPos1"), 1, glm::value_ptr(pointLightPos1));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "pointLightPos2"), 1, glm::value_ptr(pointLightPos2));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "pointLightPos3"), 1, glm::value_ptr(pointLightPos3));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "pointLightColor"), 1, glm::value_ptr(pointLightColor));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "pointLightColor1"), 1, glm::value_ptr(pointLightColor1));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "pointLightColor2"), 1, glm::value_ptr(pointLightColor2));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "pointLightColor3"), 1, glm::value_ptr(pointLightColor3));

    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "jeepSpotPos1"), 1, glm::value_ptr(jeepSpotPos1));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "jeepSpotPos2"), 1, glm::value_ptr(jeepSpotPos2));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "jeepSpotDir1"), 1, glm::value_ptr(jeepSpotDir1));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "jeepSpotDir2"), 1, glm::value_ptr(jeepSpotDir2));
    glUniform3fv(glGetUniformLocation(basicShader.shaderProgram, "jeepSpotColor"), 1,
        glm::value_ptr(jeepHeadlightsOn ? jeepSpotColor : glm::vec3(0.0f)));

    glUniform1i(glGetUniformLocation(basicShader.shaderProgram, "isHeadlight"), 0);

    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, depthMapTexture);
    glUniform1i(glGetUniformLocation(basicShader.shaderProgram, "shadowMap"), 3);
    glUniformMatrix4fv(glGetUniformLocation(basicShader.shaderProgram, "lightSpaceMatrix"),
        1, GL_FALSE, glm::value_ptr(lightSpaceMatrix)); 

    scene.Draw(basicShader);
    renderBalloon(basicShader, false);

    if (isRaining) {
        glDepthMask(GL_FALSE);
        renderRain(basicShader);
        glDepthMask(GL_TRUE);
    }

    renderHeadlights();

    skybox.Draw(skyboxShader, view, projection);
}

void renderSceneForDepthMap(gps::Shader& shader) {
    shader.useShaderProgram();
    glm::mat4 sceneModel = glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"),
        1, GL_FALSE, glm::value_ptr(sceneModel));
    scene.Draw(shader);

    glm::mat4 balloonModel = glm::translate(glm::mat4(1.0f), balloonPosition);
    balloonModel = glm::scale(balloonModel, glm::vec3(0.5f));
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"),
        1, GL_FALSE, glm::value_ptr(balloonModel));
    balloon.Draw(shader);

    if (isRaining) {
        for (size_t i = 0; i < raindrops.size(); i++) {
            glm::mat4 rainModel = glm::translate(glm::mat4(1.0f), raindrops[i].position);
            rainModel = glm::scale(rainModel, glm::vec3(0.2f, 0.8f, 0.2f));
            glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"),
                1, GL_FALSE, glm::value_ptr(rainModel));
            raindrop.Draw(shader);
        }
    }
}



void cleanup() {
    myWindow.Delete();
}

int main(int argc, const char* argv[]) {
    try {
        initOpenGLWindow();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    initOpenGLState();
    initModels();
    initShaders();
    initUniforms();
    setWindowCallbacks();
    initSkybox(false);
    initFBO();
    initRain();

    std::cout << "\n====================================\n";
    std::cout << "  OpenGL Graphics Project Controls  \n";
    std::cout << "====================================\n";
    std::cout << "MISCARE CAMERA:\n";
    std::cout << " W/A/S/D  - Deplasare camera\n";
    std::cout << " E/R      - Sus / Jos\n";
    std::cout << " Sageti   - Rotire camera\n";
    std::cout << " TAB      - Activare mouse\n\n";

    std::cout << "FUNCTII:\n";
    std::cout << " H  - Faruri Jeep pornit/oprit\n";
    std::cout << " N  - Zi / Noapte\n";
    std::cout << " L  - Lumini punctuale\n";
    std::cout << " F  - Ceata\n";
    std::cout << " P  - Ploaie\n";
    std::cout << " 0  - Tur automat camera\n";
    std::cout << " M  - Afisare harta de adancime\n\n";

    std::cout << "REDARE:\n";
    std::cout << " 1  - Mod wireframe\n";
    std::cout << " 2  - Mod puncte\n";
    std::cout << " 3  - Mod solid\n";
    std::cout << " 4  - Shading smooth pornit/oprit\n";
    std::cout << " 5/6- Rotire lumina\n";
    std::cout << " 7/8- Densitate ceata\n\n";

    std::cout << "ALTE COMENZI:\n";
    std::cout << " C  - Afisare pozitie camera\n";
    std::cout << " ESC- Iesire\n";
    std::cout << "====================================\n\n";

    while (!glfwWindowShouldClose(myWindow.getWindow())) {
        processMovement();
        updateRain();
        updateBalloon(getDeltaTime());

        if (inTour) {
            static int currentWaypoint = 0;
            static float t = 0.0f;

            if (currentWaypoint < static_cast<int>(tourPath.size()) - 1) {
                glm::vec3 newPosition = interpolate(
                    tourPath[currentWaypoint].position,
                    tourPath[currentWaypoint + 1].position, t
                );
                glm::vec3 newTarget = tourPath[currentWaypoint + 1].target;

                myCamera.setCameraPosition(newPosition);
                myCamera.setCameraDirection(glm::normalize(newTarget - newPosition));

                t += 0.01f;
                if (t >= 1.0f) {
                    t = 0.0f;
                    currentWaypoint++;
                }
            }
            else {
                inTour = false;
                currentWaypoint = 0;
            }
        }

        lightSpaceMatrix = computeLightSpaceTrMatrix();

        shadowShader.useShaderProgram();
        glUniformMatrix4fv(glGetUniformLocation(shadowShader.shaderProgram, "lightSpaceMatrix"),
            1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));

        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
        glClear(GL_DEPTH_BUFFER_BIT);

        glDisable(GL_CULL_FACE);

        renderSceneForDepthMap(shadowShader);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (showDepthMap) {
            screenQuadShader.useShaderProgram();
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, depthMapTexture);
            glUniform1i(glGetUniformLocation(screenQuadShader.shaderProgram, "depthMap"), 0);
            screenQuad.Draw(screenQuadShader);
        }
        else {
            renderScene();
        }

        glfwPollEvents();
        glfwSwapBuffers(myWindow.getWindow());
    }


    cleanup();
    return EXIT_SUCCESS;
}