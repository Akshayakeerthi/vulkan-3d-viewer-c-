#pragma once

#include "DevInit.hpp"
#include "Swapchain.hpp"
//#include "lve_window.hpp"

// std
#include <cassert>
#include <memory>
#include <vector>

namespace cre {
    class CreRenderer {
    public:
        CreRenderer(CreDevice& device);
        CreRenderer(CreDevice& device, std::vector<VkCommandBuffer> cmdBuffers, int w, int h);
        ~CreRenderer();

        CreRenderer(const CreRenderer&) = delete;
        CreRenderer& operator=(const CreRenderer&) = delete;

        void init(int w, int h);

        VkRenderPass getSwapChainRenderPass() const { return creSwapChain->getRenderPass(); }
        float getAspectRatio() const { return creSwapChain->extentAspectRatio(); }
        uint32_t getExtentWidth() { return creSwapChain->width(); }
        uint32_t getExtentHeight() { return creSwapChain->height(); }
        bool isFrameInProgress() const { return isFrameStarted; }

        VkCommandBuffer getCurrentCommandBuffer() const {
            assert(isFrameStarted && "Cannot get command buffer when frame not in progress");
            return commandBuffers[currentFrameIndex];
        }

        int getFrameIndex() const {
            assert(isFrameStarted && "Cannot get frame index when frame not in progress");
            return currentFrameIndex;
        }

        VkCommandBuffer beginFrame(int w, int h);
        void endFrame(int w, int h);
        void beginSwapChainRenderPass(VkCommandBuffer commandBuffer, bool clearS = true);
        void endSwapChainRenderPass(VkCommandBuffer commandBuffer);

    private:
        void createCommandBuffers();
        void freeCommandBuffers();
        void recreateSwapChain(int w, int h);

        CreDevice& creDevice;
        std::unique_ptr<CreSwapChain> creSwapChain;
        std::vector<VkCommandBuffer> commandBuffers;

        uint32_t currentImageIndex{ 0 };
        int currentFrameIndex{ 0 };
        bool isFrameStarted{ false };
    };
}
