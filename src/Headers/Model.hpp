#pragma once

#include "Buffer.hpp"
#include "Image.hpp"
#include "DevInit.hpp"
#include "Descriptors.hpp"

// libs
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

// std
#include <memory>
#include <vector>
#include <QTreeWidgetItem>

namespace cre {
	class CreModel {
	public:
		struct Vertex {
			glm::vec3 position{};
			glm::vec3 color{};
			glm::vec3 normal{};
			glm::vec2 uv{};

			static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
			static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();

			bool operator==(const Vertex& other) const {
				return position == other.position && color == other.color && normal == other.normal && uv == other.uv;
			}
		};

		struct Builder {
			std::vector<Vertex> vertices{};
			std::vector<uint32_t> indices{};

			void loadModel(const std::string& filepath);
		};

		CreModel(CreDevice& device, const CreModel::Builder& builder);
		~CreModel();

		CreModel(const CreModel&) = delete;
		CreModel& operator=(const CreModel&) = delete;

		static std::unique_ptr<CreModel> createModelFromFile(CreDevice& device, const std::string& filepath);

		void bind(VkCommandBuffer commandBuffer);
		void draw(VkCommandBuffer commandBuffer);

	private:
		void createVertexBuffers(const std::vector<Vertex>& vertices);
		void createIndexBuffers(const std::vector<uint32_t>& indices);

		CreDevice& creDevice;

		std::unique_ptr<CreBuffer> vertexBuffer;
		uint32_t vertexCount;

		bool hasIndexBuffer = false;
		std::unique_ptr<CreBuffer> indexBuffer;
		uint32_t indexCount;
	};

	class components
	{
	public:

		components(const components&) = default;
		components& operator=(const components&) = default;

		struct TreeID {
			QTreeWidgetItem* idx = nullptr;
			bool Hidden = false;
			bool Selected = true;
		};

		struct Light {
			glm::vec3 color{ 1. };
			float lightIntensity = 1.f;
		};

		struct Transform
		{
			glm::vec3 position{ 0.f };
			glm::vec3 rotation{ 0.f };
			glm::vec3 scale{ 1.f };

			glm::mat4 mat4() {
				const float c3 = glm::cos(rotation.z);
				const float s3 = glm::sin(rotation.z);
				const float c2 = glm::cos(rotation.x);
				const float s2 = glm::sin(rotation.x);
				const float c1 = glm::cos(rotation.y);
				const float s1 = glm::sin(rotation.y);

				//std::cout << scale.x << std::endl;

				return glm::mat4{
					{
						scale.x * (c1 * c3 + s1 * s2 * s3),
						scale.x * (c2 * s3),
						scale.x * (c1 * s2 * s3 - c3 * s1),
						0.0f,
					},
					{
						scale.y * (c3 * s1 * s2 - c1 * s3),
						scale.y * (c2 * c3),
						scale.y * (c1 * c3 * s2 + s1 * s3),
						0.0f,
					},
					{
						scale.z * (c2 * s1),
						scale.z * (-s2),
						scale.z * (c1 * c2),
						0.0f,
					},
					{position.x, position.y, position.z, 1.0f} };
			};

			glm::mat3 normalMatrix() {
				const float c3 = glm::cos(rotation.z);
				const float s3 = glm::sin(rotation.z);
				const float c2 = glm::cos(rotation.x);
				const float s2 = glm::sin(rotation.x);
				const float c1 = glm::cos(rotation.y);
				const float s1 = glm::sin(rotation.y);
				const glm::vec3 invScale = 1.0f / scale;

				return glm::mat3{
					{
						invScale.x * (c1 * c3 + s1 * s2 * s3),
						invScale.x * (c2 * s3),
						invScale.x * (c1 * s2 * s3 - c3 * s1),
					},
					{
						invScale.y * (c3 * s1 * s2 - c1 * s3),
						invScale.y * (c2 * c3),
						invScale.y * (c1 * c3 * s2 + s1 * s3),
					},
					{
						invScale.z * (c2 * s1),
						invScale.z * (-s2),
						invScale.z * (c1 * c2),
					},
				};
			};

		};

		struct ObjectUniformData {
			glm::mat4 modelMatrix{ 1.f };
			glm::mat4 normalMatrix{ 1.f };
			glm::vec4 objid{ 0.f };
			glm::vec4 selection{ 0.f };
		};

		struct Vertex {
			glm::vec3 position{};
			glm::vec3 color{};
			glm::vec3 normal{};
			glm::vec2 uv{};

			static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();

			static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();

			bool operator==(const Vertex& other) const {
				return position == other.position && color == other.color && normal == other.normal && uv == other.uv;
			}
		};

		// Ray tracing acceleration structure
		struct AccelerationStructure {
			VkAccelerationStructureKHR handle;
			uint64_t deviceAddress = 0;
			VkDeviceMemory memory;
			VkBuffer buffer;
		};

		struct RayTracingScratchBuffer
		{
			uint64_t deviceAddress = 0;
			VkBuffer handle = VK_NULL_HANDLE;
			VkDeviceMemory memory = VK_NULL_HANDLE;

			void createScratchBuffer(CreDevice* device, VkDeviceSize size)
			{
				VkBufferCreateInfo bufferCreateInfo{};
				bufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
				bufferCreateInfo.size = size;
				bufferCreateInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;
				if (vkCreateBuffer(device->device(), &bufferCreateInfo, nullptr, &handle) != VK_SUCCESS) {
					throw std::runtime_error("failed to create scratch buffer!");
				}

				VkMemoryRequirements memoryRequirements{};
				vkGetBufferMemoryRequirements(device->device(), handle, &memoryRequirements);

				VkMemoryAllocateFlagsInfo memoryAllocateFlagsInfo{};
				memoryAllocateFlagsInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO;
				memoryAllocateFlagsInfo.flags = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT_KHR;

				VkMemoryAllocateInfo memoryAllocateInfo = {};
				memoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
				memoryAllocateInfo.pNext = &memoryAllocateFlagsInfo;
				memoryAllocateInfo.allocationSize = memoryRequirements.size;
				memoryAllocateInfo.memoryTypeIndex = device->findMemoryType(memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
				if (vkAllocateMemory(device->device(), &memoryAllocateInfo, nullptr, &memory) != VK_SUCCESS) {
					throw std::runtime_error("failed to allocate memory!");
				}
				if (vkBindBufferMemory(device->device(), handle, memory, 0) != VK_SUCCESS) {
					throw std::runtime_error("failed to bind buffer memory!");
				}

				VkBufferDeviceAddressInfoKHR bufferDeviceAddressInfo{};
				bufferDeviceAddressInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
				bufferDeviceAddressInfo.buffer = handle;

				auto vkGetBufferDeviceAddressKHR = reinterpret_cast<PFN_vkGetBufferDeviceAddressKHR>(vkGetDeviceProcAddr(device->device(), "vkGetBufferDeviceAddressKHR"));
				deviceAddress = vkGetBufferDeviceAddressKHR(device->device(), &bufferDeviceAddressInfo);
			}
			/*
			void deleteScratchBuffer(VkDevice device)
			{
				if (memory != VK_NULL_HANDLE) {
					vkFreeMemory(device, memory, nullptr);
				}
				if (handle != VK_NULL_HANDLE) {
					vkDestroyBuffer(device, handle, nullptr);
				}
			}
			*/
		};

		struct entity_buffer {
			std::vector<Vertex> vertices{};
			std::vector<uint32_t> indices{};

			uint32_t vertexCount;
			uint32_t indexCount;

			std::shared_ptr<CreBuffer> vertexBuffer;
			std::shared_ptr<CreBuffer> indexBuffer;

			AccelerationStructure bottomLevelAS{};

			std::shared_ptr<CreDescriptorPool> pool{};
			std::vector<VkDescriptorSet> objectDescriptorSets;
			std::vector<std::shared_ptr<CreBuffer>> uboBuffers;

			std::shared_ptr<CreImage> texture{};

			bool hasIndexBuffer = false;

			bool loadModel(CreDevice& creDevice, const std::string& filepath);

			void createAccelerationStructureBuffer(CreDevice* device, AccelerationStructure& accelerationStructure, VkAccelerationStructureBuildSizesInfoKHR buildSizeInfo);

			uint64_t getBufferDeviceAddress(VkBuffer buffer, VkDevice device);

			void draw(VkCommandBuffer commandBuffer);

			void bind(VkCommandBuffer commandBuffer);
		};

		//RayTracingScratchBuffer createScratchBuffer(CreDevice* device, VkDeviceSize size);

		//void deleteScratchBuffer(VkDevice device, RayTracingScratchBuffer& scratchBuffer);
	};
}

