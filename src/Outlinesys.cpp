#include "Outlinesys.hpp"

// libs
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

// std
#include <array>
#include <cassert>
#include <map>
#include <stdexcept>

namespace cre {

    struct PointLightPushConstants {
        glm::vec4 position{};
        glm::vec4 color{};
        float radius;
    };

    OutlineSystem::OutlineSystem(CreDevice& device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout) {
        createPipeline(device, renderPass);
    }

    OutlineSystem::~OutlineSystem() {
        //vkDestroyPipelineLayout(creDevice.device(), pipelineLayout, nullptr);
    }
    
    void OutlineSystem::createPipeline(CreDevice& device, VkRenderPass renderPass) {
        PipelineConfigInfo pipelineConfig{};
        CrePipeline::defaultPipelineConfigInfo(pipelineConfig, device.getMsaaSamples());
        CrePipeline::enableAlphaBlending(pipelineConfig);
        pipelineConfig.attributeDescriptions.clear();
        pipelineConfig.bindingDescriptions.clear();
        pipelineConfig.renderPass = renderPass;

        pipelineConfig.pipelineLayout = pipelineLayout;

        crePipeline = std::make_unique<CrePipeline>(
            device,
            "shaders/point_light.vert.spv",
            "shaders/point_light.frag.spv",
            pipelineConfig);
    }
}