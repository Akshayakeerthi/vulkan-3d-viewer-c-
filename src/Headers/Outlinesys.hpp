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
    class OutlineSystem{
    public:
        OutlineSystem(CreDevice& device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
        ~OutlineSystem();

        OutlineSystem(const OutlineSystem&) = delete;
        OutlineSystem& operator=(const OutlineSystem&) = delete;
        
    private:
        void createPipeline(CreDevice& device, VkRenderPass renderPass);

        //CreDevice& creDevice;

        std::unique_ptr<CrePipeline> crePipeline;
    };
}
