#ifndef Skybox_hpp
#define Skybox_hpp

#if defined (__APPLE__)
#define GLFW_INCLUDE_GLCOREARB
#define GL_SILENCE_DEPRECATION
#else
#define GLEW_STATIC
#include <GL/glew.h>  
#endif

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.hpp"
#include <vector>
#include <iostream>

namespace gps {
    class Skybox {
    public:
        Skybox();
        ~Skybox();
        void Load(std::vector<const GLchar*> cubeMapFaces);
        void Draw(gps::Shader shader, glm::mat4 viewMatrix, glm::mat4 projectionMatrix);
    private:
        GLuint skyboxVAO;
        GLuint skyboxVBO;
        GLuint cubemapTexture;
        void initSkybox();
        GLuint loadSkyboxTextures(std::vector<const GLchar*> cubeMapFaces);
    };
}

#endif