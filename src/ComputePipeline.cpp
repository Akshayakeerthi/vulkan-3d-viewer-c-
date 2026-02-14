#include "ComputePipeline.hpp"

#include "Model.hpp"

#include <qdebug.h>
// std
#include <cassert>
#include <fstream>
#include <iostream>
#include <stdexcept>

#ifndef ENGINE_DIR
#define ENGINE_DIR ""
#endif

namespace cre {

    CrecompPipeline::CrecompPipeline(CreDevice& device, const std::string& compFilepath, const VkPipelineLayout& configInfo) : creDevice{ device } {
        createGraphicsPipeline(compFilepath, configInfo);
    }

    CrecompPipeline::~CrecompPipeline() {
        vkDestroyShaderModule(creDevice.device(), compShaderModule, nullptr);
        vkDestroyPipeline(creDevice.device(), computePipeline, nullptr);
    }

    std::vector<char> CrecompPipeline::readFile(const std::string& filepath) {
        std::ifstream file{ filepath, std::ios::ate | std::ios::binary };

        if (!file.is_open()) {
            throw std::runtime_error("failed to open file: " + filepath);
        }

        size_t fileSize = static_cast<size_t>(file.tellg());
        std::vector<char> buffer(fileSize);

        file.seekg(0);
        file.read(buffer.data(), fileSize);

        file.close();
        return buffer;
    }

    void CrecompPipeline::createGraphicsPipeline(const std::string& compFilepath, const VkPipelineLayout& pipelineLayout) {

        assert(pipelineLayout != VK_NULL_HANDLE && "Cannot create graphics pipeline: no pipelineLayout provided in configInfo");
        
        auto compCode = readFile(compFilepath);
        
        createShaderModule(compCode, &compShaderModule);
        
        VkPipelineShaderStageCreateInfo shaderStages;
        shaderStages.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        shaderStages.stage = VK_SHADER_STAGE_COMPUTE_BIT;
        shaderStages.module = compShaderModule;
        shaderStages.pName = "main";
        shaderStages.flags = 0;
        shaderStages.pNext = nullptr;
        shaderStages.pSpecializationInfo = nullptr;
        
        VkComputePipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
        pipelineInfo.stage = shaderStages;
        pipelineInfo.layout = pipelineLayout;
        pipelineInfo.basePipelineIndex = -1;
        pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;

        if (vkCreateComputePipelines(creDevice.device(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &computePipeline) != VK_SUCCESS) {
            throw std::runtime_error("failed to create graphics pipeline");
        }
    }

    void CrecompPipeline::createShaderModule(const std::vector<char>& code, VkShaderModule* shaderModule) {
        VkShaderModuleCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        createInfo.codeSize = code.size();
        createInfo.pCode = reinterpret_cast<const uint32_t*>(code.data());

        if (vkCreateShaderModule(creDevice.device(), &createInfo, nullptr, shaderModule) != VK_SUCCESS) {
            throw std::runtime_error("failed to create shader module");
        }
    }

    void CrecompPipeline::bind(VkCommandBuffer commandBuffer) {
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, computePipeline);
    }

}