#pragma once

#include "GCam.hpp"
#include "DevInit.hpp"
#include "FrameInfo.hpp"
#include "Cre_ECS.hpp"
#include "Pipeline.hpp"
#include "Model.hpp"

// std
#include <memory>
#include <vector>

namespace cre {
    class PointLightSystem : public System {
    public:
        PointLightSystem();
        ~PointLightSystem();

        PointLightSystem(const PointLightSystem&) = delete;
        PointLightSystem& operator=(const PointLightSystem&) = delete;

        void init(CreDevice& device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
        VkPipelineLayout getpipelineLayout() { return pipelineLayout; };
        void update(FrameInfo& frameInfo, GlobalUbo& ubo);
        void render(FrameInfo& frameInfo);

    private:
        void createPipelineLayout(CreDevice& device, VkDescriptorSetLayout globalSetLayout);
        void createPipeline(CreDevice& device, VkRenderPass renderPass);

        //CreDevice& creDevice;

        std::unique_ptr<CrePipeline> crePipeline;
        VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
    };
}
