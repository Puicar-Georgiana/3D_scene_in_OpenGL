#include "Camera.hpp"

namespace gps {

    Camera::Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp) {
        this->cameraPosition = cameraPosition;
        this->cameraTarget = cameraTarget;
        this->cameraUpDirection = cameraUp;
        this->cameraDirection = glm::normalize(cameraTarget - cameraPosition);
    }

    glm::mat4 Camera::getViewMatrix() {
        return glm::lookAt(cameraPosition, cameraTarget, cameraUpDirection);
    }

    void Camera::move(MOVE_DIRECTION direction, float speed) {
        this->cameraFrontDirection = glm::normalize(cameraTarget - cameraPosition);
        this->cameraRightDirection = glm::normalize(glm::cross(this->cameraUpDirection, this->cameraFrontDirection));

        switch (direction) {
        case MOVE_FORWARD:
            cameraPosition += cameraFrontDirection * speed;
            break;
        case MOVE_BACKWARD:
            cameraPosition -= cameraFrontDirection * speed;
            break;
        case MOVE_RIGHT:
            cameraPosition += cameraRightDirection * speed;
            break;
        case MOVE_LEFT:
            cameraPosition -= cameraRightDirection * speed;
            break;
        case MOVE_UP:
            cameraPosition += cameraUpDirection * speed;
            break;
        case MOVE_DOWN:
            cameraPosition -= cameraUpDirection * speed;
            break;
        }

        cameraTarget = cameraPosition + cameraFrontDirection;
    }

    void Camera::rotate(float pitch, float yaw) {
        glm::mat4 matrix = glm::mat4(1.0f);
        matrix = glm::rotate(matrix, glm::radians(yaw), glm::vec3(0.0f, 1.0f, 0.0f));
        matrix = glm::rotate(matrix, glm::radians(pitch), glm::normalize(glm::cross(cameraUpDirection, cameraTarget - cameraPosition)));
        cameraTarget = cameraPosition + glm::vec3(matrix * glm::vec4(cameraTarget - cameraPosition, 1.0f));
    }

    glm::vec3 Camera::getCameraPosition() {
        return this->cameraPosition;
    }

    glm::vec3 Camera::getCameraTarget() {
        return this->cameraTarget;
    }

    glm::vec3 Camera::getCameraDirection() {
        return cameraDirection;
    }

    glm::vec3 Camera::getCameraUpDirection() {
        return cameraUpDirection;
    }

    glm::vec3 Camera::getCameraFrontDirection() {
        return cameraFrontDirection;
    }

    glm::vec3 Camera::getCameraRightDirection() {
        return cameraRightDirection;
    }

    void Camera::setCameraPosition(glm::vec3 pos) {
        cameraPosition = pos;
    }

    void Camera::setCameraDirection(glm::vec3 dir) {
        cameraDirection = dir;
    }

    void Camera::setCameraTarget(glm::vec3 target) {
        cameraTarget = target;
    }
}