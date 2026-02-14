// libs
#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace cre {
    class CreCamera {
    public:

        glm::vec3 camUp = { 0.f, 1.f, 0.f };
        glm::vec3 camPos = { 0.f, 0.f, 3.f };
        glm::vec3 camDir = { 1.f, 0.f, 0.f };

        float yaw = -90;
        float pitch = 0;

        void setOrthographicProjection(float left, float right, float top, float bottom, float near, float far);

        void setPerspectiveProjection(float fovy, float aspect, float near, float far);

        void setViewDirection(glm::vec3 position, glm::vec3 direction, glm::vec3 up);

        void setViewTarget(glm::vec3 position, glm::vec3 target, glm::vec3 up);
        void setViewYXZ(glm::vec3 position, glm::vec3 rotation);

        const glm::mat4& getProjection() const { return projectionMatrix; }
        const glm::mat4& getView() const { return viewMatrix; }
        const glm::mat4& getInverseView() const { return inverseViewMatrix; }
        const glm::vec3 getPosition() const { return glm::vec3(inverseViewMatrix[3]); }

    private:
        glm::mat4 projectionMatrix{ 1.f };
        glm::mat4 viewMatrix{ 1.f };
        glm::mat4 inverseViewMatrix{ 1.f };
    };
}