#pragma once

#include "GCam.hpp"
#include "DevInit.hpp"
#include "FrameInfo.hpp"
#include "Cre_ECS.hpp"
#include "Pipeline.hpp"
#include "ComputePipeline.hpp"

#include "Model.hpp"

// std
#include <memory>
#include <vector>

namespace cre {
    class SimpleRenderSystem : public System {
    public:
        SimpleRenderSystem();
        ~SimpleRenderSystem();

        SimpleRenderSystem(const SimpleRenderSystem&) = delete;
        SimpleRenderSystem& operator=(const SimpleRenderSystem&) = delete;

        void init(CreDevice& device, VkRenderPass renderPass, VkDescriptorSetLayout outlineSetLayout, VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout objectSetLayout);
        VkPipelineLayout getpipelineLayout() { return pipelineLayout; }
        VkPipelineLayout getComppipelineLayout() { return compPipelineLayout; }
        VkPipelineLayout getoutpipelineLayout() { return outlinepipelineLayout; }
        void renderGameObjects(FrameInfo& frameInfo, VkImage image);
        void renderOutline(VkCommandBuffer commandBuffer, VkDescriptorSet globalDescriptorSet);
        void renderGameObjects(FrameInfo& frameInfo, int selectType, glm::vec3 rot, glm::vec3 mov, glm::vec3 scl);
        void dispathCompute(VkCommandBuffer commandBuffer, VkDescriptorSet globalDescriptorSet, uint32_t width, uint32_t height);

    private:
        void createPipelineLayout(CreDevice& device, VkDescriptorSetLayout outlineSetLayout, VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout objectSetLayout);
        void createPipeline(CreDevice& device, VkRenderPass renderPass);

        //CreDevice& creDevice;
        
        std::unique_ptr<CrePipeline> crePipeline;
        std::unique_ptr<CrecompPipeline> compPipeline;
        std::unique_ptr<CrePipeline> creOutlinePipeline;
        VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
        VkPipelineLayout compPipelineLayout = VK_NULL_HANDLE;
        VkPipelineLayout outlinepipelineLayout = VK_NULL_HANDLE;
    };
}