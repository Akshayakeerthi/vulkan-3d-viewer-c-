#pragma once

#include "DevInit.hpp"

// std
#include <memory>
#include <unordered_map>
#include <vector>

namespace cre {

    class CreDescriptorSetLayout {
    public:
        class Builder {
        public:
            Builder(CreDevice& creDevice) : creDevice{ creDevice } {}

            Builder& addBinding(uint32_t binding, VkDescriptorType descriptorType, VkShaderStageFlags stageFlags, uint32_t count = 1);
            std::unique_ptr<CreDescriptorSetLayout> build() const;

        private:
            CreDevice& creDevice;
            std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> bindings{};
        };

        CreDescriptorSetLayout(CreDevice& creDevice, std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> bindings);
        ~CreDescriptorSetLayout();
        CreDescriptorSetLayout(const CreDescriptorSetLayout&) = delete;
        CreDescriptorSetLayout& operator=(const CreDescriptorSetLayout&) = delete;

        VkDescriptorSetLayout getDescriptorSetLayout() const { return descriptorSetLayout; }

    private:
        CreDevice& creDevice;
        VkDescriptorSetLayout descriptorSetLayout;
        std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> bindings;

        friend class CreDescriptorWriter;
    };

    class CreDescriptorPool {
    public:
        class Builder {
        public:
            Builder(CreDevice& creDevice) : creDevice{ creDevice } {}

            Builder& addPoolSize(VkDescriptorType descriptorType, uint32_t count);
            Builder& setPoolFlags(VkDescriptorPoolCreateFlags flags);
            Builder& setMaxSets(uint32_t count);
            std::unique_ptr<CreDescriptorPool> build() const;

        private:
            CreDevice& creDevice;
            std::vector<VkDescriptorPoolSize> poolSizes{};
            uint32_t maxSets = 1000;
            VkDescriptorPoolCreateFlags poolFlags = 0;
        };

        CreDescriptorPool(CreDevice& creDevice, uint32_t maxSets, VkDescriptorPoolCreateFlags poolFlags,
            const std::vector<VkDescriptorPoolSize>& poolSizes);
        ~CreDescriptorPool();
        CreDescriptorPool(const CreDescriptorPool&) = delete;
        CreDescriptorPool& operator=(const CreDescriptorPool&) = delete;

        bool allocateDescriptor(const VkDescriptorSetLayout descriptorSetLayout, VkDescriptorSet& descriptor) const;

        void freeDescriptors(std::vector<VkDescriptorSet>& descriptors) const;

        void resetPool();

    private:
        CreDevice& creDevice;
        VkDescriptorPool descriptorPool;

        friend class CreDescriptorWriter;
    };

    class CreDescriptorWriter {
    public:
        CreDescriptorWriter(CreDescriptorSetLayout& setLayout, CreDescriptorPool& pool);

        CreDescriptorWriter& writeBuffer(uint32_t binding, VkDescriptorBufferInfo* bufferInfo);
        CreDescriptorWriter& writeImage(uint32_t binding, VkDescriptorImageInfo* imageInfo);

        bool build(VkDescriptorSet& set);
        void overwrite(VkDescriptorSet& set);

    private:
        CreDescriptorSetLayout& setLayout;
        CreDescriptorPool& pool;
        std::vector<VkWriteDescriptorSet> writes;
    };

}