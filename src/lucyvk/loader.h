#pragma once

// #include "lucyvk/renderer.h"
#include <filesystem>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

#include "lucyvk/materials.h"


// std::optional<std::vector<std::shared_ptr<MeshAsset>>> loadGltfMeshes(std::filesystem::path filePath);
struct LoadedGLTF : public IRenderable {
    // storage for all the data on a given glTF file
    std::unordered_map<std::string, std::shared_ptr<MeshAsset>> meshes;
    std::unordered_map<std::string, std::shared_ptr<Node>> nodes;
    std::unordered_map<std::string, lvk_image> images;
    std::unordered_map<std::string, std::shared_ptr<GLTFMaterial>> materials;

    // nodes that dont have a parent, for iterating through the file in tree order
    std::vector<std::shared_ptr<Node>> top_nodes;

    std::vector<VkSampler> samplers;

    lvk_descriptor_allocator_growable descriptor_pool;

    lvk_buffer material_data_buffer;

    // VulkanEngine* creator;

    ~LoadedGLTF() {
		destroy();
	};

    virtual void Draw(const glm::mat4& top_matrix, DrawContext& ctx);

private:
    void destroy();
};

