#pragma once

#include "GCam.hpp"
#include "Cre_ECS.hpp"

// lib
#include <vulkan/vulkan.h>

namespace cre {

    int constexpr MAX_LIGHTS = 10;

    struct PointLight {
        glm::vec4 position{};  // ignore w
        glm::vec4 color{};     // w is intensity
    };

    struct GlobalUbo {
        glm::mat4 projection{ 1.f };
        glm::mat4 view{ 1.f };
        glm::mat4 inverseView{ 1.f };
        glm::vec4 screenSize{ 1.f, 1.f, 1.f, 1.f };
        glm::vec4 ambientLightColor{ 1.f, 1.f, 1.f, .02f };  // w is intensity
        PointLight pointLights[MAX_LIGHTS];
        int numLights = 0;
    };

    struct PixelSsbo {
        glm::vec2 pix{ 0.f, 0.f };  // w is intensity
        glm::vec2 depth{ 0.f, 0.f };
        glm::vec2 cord{ 0.5f, 0.5f };
    };

    struct FrameInfo {
        int frameIndex;
        float frameTime;
        VkCommandBuffer commandBuffer;
        CreCamera& camera;
        VkDescriptorSet globalDescriptorSet;
        Coordinator& gameObject;
    };
}