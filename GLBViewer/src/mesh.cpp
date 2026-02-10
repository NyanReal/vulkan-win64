#define TINYGLTF_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "mesh.h"
#include <algorithm>
#include <iostream>
#include <tiny_gltf.h>


VkVertexInputBindingDescription Vertex::getBindingDescription() {
  VkVertexInputBindingDescription desc{};
  desc.binding = 0;
  desc.stride = sizeof(Vertex);
  desc.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
  return desc;
}

std::vector<VkVertexInputAttributeDescription>
Vertex::getAttributeDescriptions() {
  std::vector<VkVertexInputAttributeDescription> attrs(3);
  attrs[0] = {0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, position)};
  attrs[1] = {1, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, normal)};
  attrs[2] = {2, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, texCoord)};
  return attrs;
}

bool Mesh::loadFromGLB(const std::string &filepath, VulkanContext &context) {
  tinygltf::Model model;
  tinygltf::TinyGLTF loader;
  std::string err, warn;

  bool ret = loader.LoadBinaryFromFile(&model, &err, &warn, filepath);
  if (!warn.empty())
    std::cout << "[glTF warn] " << warn << std::endl;
  if (!err.empty())
    std::cerr << "[glTF error] " << err << std::endl;
  if (!ret)
    return false;

  std::vector<Vertex> vertices;
  std::vector<uint32_t> indices;
  glm::vec3 minBounds(std::numeric_limits<float>::max());
  glm::vec3 maxBounds(std::numeric_limits<float>::lowest());

  for (const auto &mesh : model.meshes) {
    for (const auto &primitive : mesh.primitives) {
      MeshPrimitive meshPrim;
      meshPrim.vertexOffset = static_cast<int32_t>(vertices.size());
      meshPrim.indexOffset = static_cast<uint32_t>(indices.size());

      // Positions
      const auto &posAccessor =
          model.accessors[primitive.attributes.at("POSITION")];
      const auto &posView = model.bufferViews[posAccessor.bufferView];
      const auto &posBuffer = model.buffers[posView.buffer];
      const float *posData = reinterpret_cast<const float *>(
          &posBuffer.data[posView.byteOffset + posAccessor.byteOffset]);

      // Normals
      const float *normalData = nullptr;
      if (primitive.attributes.count("NORMAL")) {
        const auto &normAccessor =
            model.accessors[primitive.attributes.at("NORMAL")];
        const auto &normView = model.bufferViews[normAccessor.bufferView];
        const auto &normBuffer = model.buffers[normView.buffer];
        normalData = reinterpret_cast<const float *>(
            &normBuffer.data[normView.byteOffset + normAccessor.byteOffset]);
      }

      // Tex coords
      const float *texData = nullptr;
      if (primitive.attributes.count("TEXCOORD_0")) {
        const auto &texAccessor =
            model.accessors[primitive.attributes.at("TEXCOORD_0")];
        const auto &texView = model.bufferViews[texAccessor.bufferView];
        const auto &texBuffer = model.buffers[texView.buffer];
        texData = reinterpret_cast<const float *>(
            &texBuffer.data[texView.byteOffset + texAccessor.byteOffset]);
      }

      for (size_t i = 0; i < posAccessor.count; i++) {
        Vertex v{};
        v.position =
            glm::vec3(posData[i * 3], posData[i * 3 + 1], posData[i * 3 + 2]);
        v.normal = normalData
                       ? glm::vec3(normalData[i * 3], normalData[i * 3 + 1],
                                   normalData[i * 3 + 2])
                       : glm::vec3(0.0f, 1.0f, 0.0f);
        v.texCoord = texData ? glm::vec2(texData[i * 2], texData[i * 2 + 1])
                             : glm::vec2(0.0f);
        vertices.push_back(v);

        minBounds = glm::min(minBounds, v.position);
        maxBounds = glm::max(maxBounds, v.position);
      }

      // Indices
      if (primitive.indices >= 0) {
        const auto &idxAccessor = model.accessors[primitive.indices];
        const auto &idxView = model.bufferViews[idxAccessor.bufferView];
        const auto &idxBuffer = model.buffers[idxView.buffer];
        const uint8_t *idxData =
            &idxBuffer.data[idxView.byteOffset + idxAccessor.byteOffset];

        for (size_t i = 0; i < idxAccessor.count; i++) {
          uint32_t index = 0;
          switch (idxAccessor.componentType) {
          case TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT:
            index = reinterpret_cast<const uint16_t *>(idxData)[i];
            break;
          case TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT:
            index = reinterpret_cast<const uint32_t *>(idxData)[i];
            break;
          case TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE:
            index = idxData[i];
            break;
          }
          indices.push_back(index);
        }
        meshPrim.indexCount = static_cast<uint32_t>(idxAccessor.count);
      }
      m_primitives.push_back(meshPrim);
    }
  }

  m_totalIndexCount = static_cast<uint32_t>(indices.size());
  m_center = (minBounds + maxBounds) * 0.5f;
  m_radius = glm::length(maxBounds - minBounds) * 0.5f;

  if (vertices.empty())
    return false;

  // Create vertex buffer
  VkDeviceSize vbSize = sizeof(Vertex) * vertices.size();
  VkBuffer stagingBuffer;
  VkDeviceMemory stagingMemory;
  context.createBuffer(vbSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                       VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                           VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                       stagingBuffer, stagingMemory);
  void *data;
  vkMapMemory(context.getDevice(), stagingMemory, 0, vbSize, 0, &data);
  memcpy(data, vertices.data(), vbSize);
  vkUnmapMemory(context.getDevice(), stagingMemory);

  context.createBuffer(vbSize,
                       VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                           VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                       VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, m_vertexBuffer,
                       m_vertexBufferMemory);
  context.copyBuffer(stagingBuffer, m_vertexBuffer, vbSize);
  vkDestroyBuffer(context.getDevice(), stagingBuffer, nullptr);
  vkFreeMemory(context.getDevice(), stagingMemory, nullptr);

  // Create index buffer
  if (!indices.empty()) {
    VkDeviceSize ibSize = sizeof(uint32_t) * indices.size();
    context.createBuffer(ibSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                         VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                             VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                         stagingBuffer, stagingMemory);
    vkMapMemory(context.getDevice(), stagingMemory, 0, ibSize, 0, &data);
    memcpy(data, indices.data(), ibSize);
    vkUnmapMemory(context.getDevice(), stagingMemory);

    context.createBuffer(ibSize,
                         VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                             VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, m_indexBuffer,
                         m_indexBufferMemory);
    context.copyBuffer(stagingBuffer, m_indexBuffer, ibSize);
    vkDestroyBuffer(context.getDevice(), stagingBuffer, nullptr);
    vkFreeMemory(context.getDevice(), stagingMemory, nullptr);
  }

  std::cout << "[Mesh] Loaded " << vertices.size() << " vertices, "
            << indices.size() << " indices" << std::endl;
  return true;
}

void Mesh::cleanup(VkDevice device) {
  if (m_indexBuffer != VK_NULL_HANDLE) {
    vkDestroyBuffer(device, m_indexBuffer, nullptr);
    vkFreeMemory(device, m_indexBufferMemory, nullptr);
  }
  if (m_vertexBuffer != VK_NULL_HANDLE) {
    vkDestroyBuffer(device, m_vertexBuffer, nullptr);
    vkFreeMemory(device, m_vertexBufferMemory, nullptr);
  }
}
