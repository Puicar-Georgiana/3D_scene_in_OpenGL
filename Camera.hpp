#ifndef Camera_hpp
#define Camera_hpp

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>

namespace gps {

    enum MOVE_DIRECTION { MOVE_FORWARD, MOVE_BACKWARD, MOVE_RIGHT, MOVE_LEFT, MOVE_UP, MOVE_DOWN };

    class Camera {
    public:
        Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp);
        glm::mat4 getViewMatrix();
        void move(MOVE_DIRECTION direction, float speed);
        void rotate(float pitch, float yaw);
        glm::vec3 getCameraPosition();
        glm::vec3 getCameraTarget();
        glm::vec3 getCameraDirection();
        glm::vec3 getCameraUpDirection();
        glm::vec3 getCameraFrontDirection();
        glm::vec3 getCameraRightDirection();
        void setCameraPosition(glm::vec3 pos);
        void setCameraDirection(glm::vec3 dir);
        void setCameraTarget(glm::vec3 target);

    private:
        glm::vec3 cameraPosition;
        glm::vec3 cameraTarget;
        glm::vec3 cameraFrontDirection;
        glm::vec3 cameraRightDirection;
        glm::vec3 cameraUpDirection;
        glm::vec3 cameraDirection;
    };
}

#endif