#pragma once

#include "Buffer.hpp"
#include "DevInit.hpp"

// libs
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

// std
#include <memory>
#include <vector>

namespace cre {
    class CreImage {
    public:

        CreImage(CreDevice& device);
        CreImage(CreDevice& device, const std::string& filepath);
        CreImage(CreDevice& device, uint32_t width, uint32_t height);
        ~CreImage();

        CreImage(const CreImage&) = delete;
        CreImage& operator=(const CreImage&) = delete;

        static std::unique_ptr<CreImage> createImageFromFile(CreDevice& device, const std::string& filepath, uint32_t width, uint32_t height, bool texture = true, bool storage = false, bool cubeMap = false, bool map3D = false);

        VkDescriptorImageInfo descriptorInfo(VkImageLayout layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        void createStorageImage(VkFormat imageFormat, uint32_t texWidth, uint32_t texHeight);
        VkImage getTeximage() { return textureImage; };

    private:
        CreDevice& creDevice;

        void createTextureImage(const std::string& filepath);
        void createTextureImageView();
        void createTextureSampler();
        void create3DMapImage();

        void transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t mipLevels);
        void generateMipmaps(VkImage image, VkFormat imageFormat, int32_t texWidth, int32_t texHeight, uint32_t mipLevels);
        VkImageView createImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, uint32_t mipLevels);

        uint32_t mipLevels;
        VkDeviceSize imageSize;

        VkImage textureImage;
        VkDeviceMemory textureImageMemory;
        VkImageView textureImageView;
        VkSampler textureSampler;
    };
}
