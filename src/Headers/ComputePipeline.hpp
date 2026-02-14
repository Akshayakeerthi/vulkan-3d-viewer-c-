#pragma once

#include "DevInit.hpp"

// std
#include <string>
#include <vector>

namespace cre {

    class CrecompPipeline {
    public:
        CrecompPipeline(CreDevice& device, const std::string& compFilepath,
            const VkPipelineLayout& pipelineLayout);
        ~CrecompPipeline();

        CrecompPipeline(const CrecompPipeline&) = delete;
        CrecompPipeline& operator=(const CrecompPipeline&) = delete;

        void bind(VkCommandBuffer commandBuffer);

    private:
        static std::vector<char> readFile(const std::string& filepath);

        void createGraphicsPipeline(const std::string& compFilepath, const VkPipelineLayout& pipelineLayout);

        void createShaderModule(const std::vector<char>& code, VkShaderModule* shaderModule);

        CreDevice& creDevice;
        VkPipeline computePipeline;
        VkShaderModule compShaderModule;
    };
}