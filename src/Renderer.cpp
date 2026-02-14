#include "Renderer.hpp"

// std
#include <array>
#include <cassert>
#include <stdexcept>

namespace cre {

    CreRenderer::CreRenderer(CreDevice& device) : creDevice{ device } {}

    CreRenderer::CreRenderer(CreDevice& device, std::vector<VkCommandBuffer> cmdBuffers, int w, int h) : creDevice{ device } {
        commandBuffers = cmdBuffers;
        recreateSwapChain(w, h);
    }

    void CreRenderer::init(int w, int h) {
        recreateSwapChain(w, h);
        createCommandBuffers();
    }

    CreRenderer::~CreRenderer() { freeCommandBuffers(); }

    void CreRenderer::recreateSwapChain(int w, int h) {
        VkExtent2D extent{ (unsigned int)w, (unsigned int)h };

        while (extent.width == 0 || extent.height == 0) {
            extent = { (unsigned int)w, (unsigned int)h };
            //glfwWaitEvents();
        }
        vkDeviceWaitIdle(creDevice.device());

        if (creSwapChain == nullptr) {
            creSwapChain = std::make_unique<CreSwapChain>(creDevice, extent);
        }
        else {
            std::shared_ptr<CreSwapChain> oldSwapChain = std::move(creSwapChain);
            creSwapChain = std::make_unique<CreSwapChain>(creDevice, extent, oldSwapChain);

            if (!oldSwapChain->compareSwapFormats(*creSwapChain.get())) {
                throw std::runtime_error("Swap chain image(or depth) format has changed!");
            }
        }
    }

    void CreRenderer::createCommandBuffers() {
        commandBuffers.resize(CreSwapChain::MAX_FRAMES_IN_FLIGHT);

        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandPool = creDevice.getCommandPool();
        allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());

        if (vkAllocateCommandBuffers(creDevice.device(), &allocInfo, commandBuffers.data()) != VK_SUCCESS) {
            throw std::runtime_error("failed to allocate command buffers!");
        }
    }

    void CreRenderer::freeCommandBuffers() {
        vkFreeCommandBuffers(
            creDevice.device(),
            creDevice.getCommandPool(),
            static_cast<uint32_t>(commandBuffers.size()),
            commandBuffers.data());

        commandBuffers.clear();
    }

    VkCommandBuffer CreRenderer::beginFrame(int w, int h) {
        assert(!isFrameStarted && "Can't call beginFrame while already in progress");

        auto result = creSwapChain->acquireNextImage(&currentImageIndex);
        if (result == VK_ERROR_OUT_OF_DATE_KHR) {
            recreateSwapChain(w, h);
            return nullptr;
        }

        if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
            throw std::runtime_error("failed to acquire swap chain image!");
        }

        isFrameStarted = true;

        auto commandBuffer = getCurrentCommandBuffer();
        VkCommandBufferBeginInfo beginInfo{};

        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

        if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
            throw std::runtime_error("failed to begin recording command buffer!");
        }
        return commandBuffer;
    }

    void CreRenderer::endFrame(int w, int h) {
        assert(isFrameStarted && "Can't call endFrame while frame is not in progress");
        auto commandBuffer = getCurrentCommandBuffer();
        if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
            throw std::runtime_error("failed to record command buffer!");
        }

        auto result = creSwapChain->submitCommandBuffers(&commandBuffer, &currentImageIndex);
        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR) {
            //creDevice.resetWindowResizedFlag();
            recreateSwapChain(w, h);
        }
        else if (result != VK_SUCCESS) {
            throw std::runtime_error("failed to present swap chain image!");
        }

        isFrameStarted = false;
        currentFrameIndex = (currentFrameIndex + 1) % CreSwapChain::MAX_FRAMES_IN_FLIGHT;
    }

    void CreRenderer::beginSwapChainRenderPass(VkCommandBuffer commandBuffer, bool clearS) {
        assert(isFrameStarted && "Can't call beginSwapChainRenderPass if frame is not in progress");
        assert(commandBuffer == getCurrentCommandBuffer() && "Can't begin render pass on command buffer from a different frame");

        VkRenderPassBeginInfo renderPassInfo{};

        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassInfo.renderPass = creSwapChain->getRenderPass();
        renderPassInfo.framebuffer = creSwapChain->getFrameBuffer(currentImageIndex);

        renderPassInfo.renderArea.offset = { 0, 0 };
        renderPassInfo.renderArea.extent = creSwapChain->getSwapChainExtent();

        std::array<VkClearValue, 2> clearValues{};

        if (clearS) {
            clearValues[0].color = { 0.01f, 0.01f, 0.01f, 1.0f };
            clearValues[1].depthStencil = { 1.0f, 0 };
        }
        else {
            clearValues[0].color = { 0.0f, 0.0f, 0.0f, 0.0f };
            clearValues[1].depthStencil = { 1.0f, 0 };
        }
        renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
        renderPassInfo.pClearValues = clearValues.data();

        vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = static_cast<float>(creSwapChain->getSwapChainExtent().width);
        viewport.height = static_cast<float>(creSwapChain->getSwapChainExtent().height);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;
        VkRect2D scissor{ {0, 0}, creSwapChain->getSwapChainExtent() };
        vkCmdSetViewport(commandBuffer, 0, 1, &viewport);
        vkCmdSetScissor(commandBuffer, 0, 1, &scissor);
    }

    void CreRenderer::endSwapChainRenderPass(VkCommandBuffer commandBuffer) {
        assert(isFrameStarted && "Can't call endSwapChainRenderPass if frame is not in progress");
        assert(commandBuffer == getCurrentCommandBuffer() && "Can't end render pass on command buffer from a different frame");
        vkCmdEndRenderPass(commandBuffer);
    }

}