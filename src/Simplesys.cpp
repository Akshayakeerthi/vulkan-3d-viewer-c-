#include "Simplesys.hpp"

// libs
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <QApplication>
#include <QScreen>
#include <qdebug.h>

// std
#include <array>
#include <cassert>
#include <stdexcept>
#include <iostream>

namespace cre {

    struct SimplePushConstantData {
        glm::mat4 modelMatrix{ 1.f };
        glm::mat4 normalMatrix{ 1.f };
    };

    SimpleRenderSystem::SimpleRenderSystem(){

        //createPipelineLayout(globalSetLayout, objectSetLayout);
        //createPipeline(renderPass);
    }

    SimpleRenderSystem::~SimpleRenderSystem() {
        //vkDestroyPipelineLayout(creDevice.device(), pipelineLayout, nullptr);
    }

    void SimpleRenderSystem::init(CreDevice& device, VkRenderPass renderPass, VkDescriptorSetLayout outlineSetLayout, VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout objectSetLayout) {

        createPipelineLayout(device, outlineSetLayout, globalSetLayout, objectSetLayout);
        createPipeline(device, renderPass);
    }

    void SimpleRenderSystem::createPipelineLayout(CreDevice& device, VkDescriptorSetLayout outlineSetLayout, VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout objectSetLayout) {
        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = sizeof(SimplePushConstantData);

        std::array<VkDescriptorSetLayout, 2> descriptorSetLayouts{ globalSetLayout, objectSetLayout };

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
        pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
        if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create pipeline layout!");
        }

        std::array<VkDescriptorSetLayout, 1> compDescSetLayouts{ globalSetLayout };

        VkPipelineLayoutCreateInfo compPipelineLayoutInfo{};
        compPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        compPipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(compDescSetLayouts.size());
        compPipelineLayoutInfo.pSetLayouts = compDescSetLayouts.data();
        compPipelineLayoutInfo.pushConstantRangeCount = 0;

        if (vkCreatePipelineLayout(device.device(), &compPipelineLayoutInfo, nullptr, &compPipelineLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create pipeline layout!");
        }

        std::array<VkDescriptorSetLayout, 1> outDescSetLayouts{ outlineSetLayout };

        VkPipelineLayoutCreateInfo outPipelineLayoutInfo{};
        outPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        outPipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(outDescSetLayouts.size());
        outPipelineLayoutInfo.pSetLayouts = outDescSetLayouts.data();
        outPipelineLayoutInfo.pushConstantRangeCount = 0;

        if (vkCreatePipelineLayout(device.device(), &outPipelineLayoutInfo, nullptr, &outlinepipelineLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create pipeline layout!");
        }
    }

    void SimpleRenderSystem::createPipeline(CreDevice& device, VkRenderPass renderPass) {
        assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout");

        compPipeline = std::make_unique<CrecompPipeline>(
            device,
            "shaders/compute_shader.comp.spv",
            compPipelineLayout);

        PipelineConfigInfo pipelineConfig{};
        CrePipeline::defaultPipelineConfigInfo(pipelineConfig, device.getMsaaSamples());
        pipelineConfig.renderPass = renderPass;
        pipelineConfig.pipelineLayout = pipelineLayout;
         
        crePipeline = std::make_unique<CrePipeline>(
            device,
            "shaders/simple_shader.vert.spv",
            "shaders/simple_shader.frag.spv",
            pipelineConfig);
        
        pipelineConfig.pipelineLayout = outlinepipelineLayout;
        pipelineConfig.attributeDescriptions.clear();
        pipelineConfig.bindingDescriptions.clear();

        pipelineConfig.depthStencilInfo.back = {};
        pipelineConfig.depthStencilInfo.front = {};
        /*
        pipelineConfig.dynamicStateEnables = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_LINE_WIDTH };
        pipelineConfig.dynamicStateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        pipelineConfig.dynamicStateInfo.pDynamicStates = pipelineConfig.dynamicStateEnables.data();
        pipelineConfig.dynamicStateInfo.dynamicStateCount = static_cast<uint32_t>(pipelineConfig.dynamicStateEnables.size());
        pipelineConfig.rasterizationInfo.lineWidth = 0.1f;
        */
        creOutlinePipeline = std::make_unique<CrePipeline>(
            device,
            "shaders/outline.vert.spv",
            "shaders/outline.frag.spv",
            pipelineConfig);
    }
    
    void SimpleRenderSystem::renderGameObjects(FrameInfo& frameInfo, VkImage image) {
        
        vkCmdBindDescriptorSets(
            frameInfo.commandBuffer,
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            pipelineLayout,
            0,
            1,
            &frameInfo.globalDescriptorSet,
            //&frameInfo.pixelDescriptorSet,
            0,
            nullptr);

        crePipeline->bind(frameInfo.commandBuffer);

        for (auto const& entity : mEntities) {
            SimplePushConstantData push{};
            push.modelMatrix = frameInfo.gameObject.GetComponent<components::Transform>(entity).mat4();
            push.normalMatrix = frameInfo.gameObject.GetComponent<components::Transform>(entity).normalMatrix();

            vkCmdBindDescriptorSets(
                frameInfo.commandBuffer,
                VK_PIPELINE_BIND_POINT_GRAPHICS,
                pipelineLayout,
                1,
                1,
                &frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).objectDescriptorSets[frameInfo.frameIndex],
                //&frameInfo.pixelDescriptorSet,
                0,
                nullptr);

            vkCmdPushConstants(
                frameInfo.commandBuffer,
                pipelineLayout,
                VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                0,
                sizeof(SimplePushConstantData),
                &push);
            frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).bind(frameInfo.commandBuffer);
            frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).draw(frameInfo.commandBuffer);
        }
    }

    void SimpleRenderSystem::renderOutline(VkCommandBuffer commandBuffer, VkDescriptorSet globalDescriptorSet) {
        vkCmdBindDescriptorSets(
            commandBuffer,
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            outlinepipelineLayout,
            0,
            1,
            &globalDescriptorSet,
            //&frameInfo.pixelDescriptorSet,
            0,
            nullptr);

        creOutlinePipeline->bind(commandBuffer);
        vkCmdDraw(commandBuffer, 3, 1, 0, 0);
    }

    void SimpleRenderSystem::dispathCompute(VkCommandBuffer commandBuffer, VkDescriptorSet globalDescriptorSet, uint32_t width, uint32_t height) {

        compPipeline->bind(commandBuffer);
        vkCmdBindDescriptorSets(
            commandBuffer,
            VK_PIPELINE_BIND_POINT_COMPUTE,
            compPipelineLayout,
            0,
            1,
            &globalDescriptorSet,
            0,
            nullptr);
        auto const rec = QApplication::primaryScreen()->availableGeometry();
        
        vkCmdDispatch(commandBuffer, static_cast<uint32_t>((width * height) / 64), 1, 1);
    }

    void SimpleRenderSystem::renderGameObjects(FrameInfo& frameInfo, int selectType, glm::vec3 rot, glm::vec3 mov, glm::vec3 scl) {
        crePipeline->bind(frameInfo.commandBuffer);

        vkCmdBindDescriptorSets(
            frameInfo.commandBuffer,
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            pipelineLayout,
            0,
            1,
            &frameInfo.globalDescriptorSet,
            //&frameInfo.pixelDescriptorSet,
            0,
            nullptr);

        for (auto const& entity : mEntities) {
            if (frameInfo.gameObject.GetComponent<components::TreeID>(entity).Hidden) continue;
            if (frameInfo.gameObject.GetComponent<components::TreeID>(entity).Selected) {
                if (selectType == 1) {
                    frameInfo.gameObject.GetComponent<components::TreeID>(entity).Selected = false;
                    frameInfo.gameObject.GetComponent<components::ObjectUniformData>(entity).selection[3] = 0.f;
                    frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).uboBuffers[0]->writeToBuffer(&frameInfo.gameObject.GetComponent<components::ObjectUniformData>(entity));
                    frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).uboBuffers[1]->writeToBuffer(&frameInfo.gameObject.GetComponent<components::ObjectUniformData>(entity));
                    frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).uboBuffers[2]->writeToBuffer(&frameInfo.gameObject.GetComponent<components::ObjectUniformData>(entity));

                }
                //else if (selectType == 2) continue;
                else {
                    frameInfo.gameObject.GetComponent<components::Transform>(entity).position += mov;
                    frameInfo.gameObject.GetComponent<components::Transform>(entity).scale += scl;
                    frameInfo.gameObject.GetComponent<components::Transform>(entity).rotation += rot;
                }
            }

            SimplePushConstantData push{};
            push.modelMatrix = frameInfo.gameObject.GetComponent<components::Transform>(entity).mat4();
            push.normalMatrix = frameInfo.gameObject.GetComponent<components::Transform>(entity).normalMatrix();

            vkCmdBindDescriptorSets(
                frameInfo.commandBuffer,
                VK_PIPELINE_BIND_POINT_GRAPHICS,
                pipelineLayout,
                1,
                1,
                &frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).objectDescriptorSets[frameInfo.frameIndex],
                //&frameInfo.pixelDescriptorSet,
                0,
                nullptr);

            vkCmdPushConstants(
                frameInfo.commandBuffer,
                pipelineLayout,
                VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                0,
                sizeof(SimplePushConstantData),
                &push);
            frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).bind(frameInfo.commandBuffer);
            frameInfo.gameObject.GetComponent<components::entity_buffer>(entity).draw(frameInfo.commandBuffer);
        }
    }
}