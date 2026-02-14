#include "Lightsys.hpp"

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

    PointLightSystem::PointLightSystem() {}

    PointLightSystem::~PointLightSystem() {
        //vkDestroyPipelineLayout(creDevice.device(), pipelineLayout, nullptr);
    }

    void PointLightSystem::init(CreDevice& device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout) {
        createPipelineLayout(device, globalSetLayout);
        createPipeline(device, renderPass);
    }

    void PointLightSystem::createPipelineLayout(CreDevice& device, VkDescriptorSetLayout globalSetLayout) {
        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = sizeof(PointLightPushConstants);

        std::vector<VkDescriptorSetLayout> descriptorSetLayouts{ globalSetLayout };

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
        pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
        if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create pipeline layout!");
        }
    }

    void PointLightSystem::createPipeline(CreDevice& device, VkRenderPass renderPass) {
        assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout");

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

    void PointLightSystem::update(FrameInfo& frameInfo, GlobalUbo& ubo) {
        auto rotateLight = glm::rotate(glm::mat4(1.f), 0.5f * frameInfo.frameTime, { 0.f, -1.f, 0.f });
        int lightIndex = 0;
        //assert(ubo.numLights < MAX_LIGHTS && "Point lights exceed maximum specified");

        for (auto const& entity : mEntities) {

            lightIndex = entity;
            //auto& obj = kv.second;
            //if (obj.pointLight == nullptr) continue;

            // update light position
            frameInfo.gameObject.GetComponent<components::Transform>(entity).position = glm::vec3(rotateLight * glm::vec4(frameInfo.gameObject.GetComponent<components::Transform>(entity).position, 1.f));

            // copy light to ubo
            ubo.pointLights[lightIndex].position = glm::vec4(frameInfo.gameObject.GetComponent<components::Transform>(entity).position, 1.f);
            ubo.pointLights[lightIndex].color = glm::vec4(frameInfo.gameObject.GetComponent<components::Light>(entity).color, frameInfo.gameObject.GetComponent<components::Light>(entity).lightIntensity);
        }
    }

    void PointLightSystem::render(FrameInfo& frameInfo) {
        // sort lights
        std::map<float, Entity> sorted;
        for (auto const& entity : mEntities) {
            //auto& obj = kv.second;
            //if (obj.pointLight == nullptr) continue;

            // calculate distance
            auto offset = frameInfo.camera.getPosition() - frameInfo.gameObject.GetComponent<components::Transform>(entity).position;
            float disSquared = glm::dot(offset, offset);
            sorted[disSquared] = entity;
        }

        crePipeline->bind(frameInfo.commandBuffer);

        vkCmdBindDescriptorSets(
            frameInfo.commandBuffer,
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            pipelineLayout,
            0,
            1,
            &frameInfo.globalDescriptorSet,
            0,
            nullptr);

        // iterate through sorted lights in reverse order
        for (auto it = sorted.rbegin(); it != sorted.rend(); ++it) {
            // use game obj id to find light object
            //auto& obj = frameInfo.gameLights.at(it->second);

            PointLightPushConstants push{};
            push.position = glm::vec4(frameInfo.gameObject.GetComponent<components::Transform>(it->second).position, 1.f);
            push.color = glm::vec4(frameInfo.gameObject.GetComponent<components::Light>(it->second).color, frameInfo.gameObject.GetComponent<components::Light>(it->second).lightIntensity);
            push.radius = frameInfo.gameObject.GetComponent<components::Transform>(it->second).scale.x;

            vkCmdPushConstants(
                frameInfo.commandBuffer,
                pipelineLayout,
                VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                0,
                sizeof(PointLightPushConstants),
                &push);

            vkCmdDraw(frameInfo.commandBuffer, 6, 1, 0, 0);
        }
    }

}