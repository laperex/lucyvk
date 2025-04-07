#pragma once

#include "lucyvk/descriptors.h"
#include <lucylm/math.hpp>
#include <memory>


// Render Architecture
enum class MaterialPass: uint8_t {
    MainColor,
    Transparent,
    Other
};

struct MaterialPipeline {
	lvk_pipeline pipeline;
	lvk_pipeline_layout layout;
};

struct MaterialInstance {
    MaterialPipeline* mat_pipeline;
    lvk_descriptor_set material_descriptor_set;
    MaterialPass pass_type;
};

// // base class for a renderable dynamic object
// class IRenderable {
//     virtual void Draw(const glm::mat4& top_matrix, DrawContext& ctx) = 0;
// };


struct GLTFMetallic_Roughness {
	MaterialPipeline opaque_pipeline;
	MaterialPipeline transparent_pipeline;

	VkDescriptorSetLayout material_descriptor_layout;

	struct MaterialConstants {
		glm::vec4 color_factors;
		glm::vec4 metal_rough_factors;
		//padding, we need it anyway for uniform buffers
		glm::vec4 extra[14];
	};

	struct MaterialResources {
		lvk_image color_image;
		lvk_image_view color_image_view;
		lvk_sampler color_sampler;

		lvk_image metal_rough_image;
		lvk_image_view metal_rough_image_view;
		lvk_sampler metal_rough_sampler;

		VkBuffer data_buffer;
		uint32_t data_buffer_offset;
	};

	lvk_descriptor_writer writer;

	void build_pipelines(const lvk_device& device);
	// void clear_resources(const lvk_device& device);

	// MaterialInstance write_material(const lvk_device& device, MaterialPass pass, const MaterialResources& resources, lvk_descriptor_allocator_growable& descriptor_allocator);
};


// IRenderable


// holds the resources needed for a mesh
struct GPUMeshBuffers {
    lvk_buffer index_buffer;
    lvk_buffer vertex_buffer;
    VkDeviceAddress vertex_buffer_address;
};


struct GLTFMaterial {
	MaterialInstance data;
};


struct GeoSurface {
    uint32_t start_index;
    uint32_t count;
	std::shared_ptr<GLTFMaterial> material;
};

struct MeshAsset {
    std::string name;

    std::vector<GeoSurface> surfaces;
    GPUMeshBuffers mesh_buffers;
};

struct DrawContext;

// base class for a renderable dynamic object
class IRenderable {

    virtual void Draw(const glm::mat4& top_matrix, DrawContext& ctx) = 0;
};

// implementation of a drawable scene node.
// the scene node can hold children and will also keep a transform to propagate
// to them
struct Node : public IRenderable {
	// parent pointer must be a weak pointer to avoid circular dependencies
    std::weak_ptr<Node> parent;
    std::vector<std::shared_ptr<Node>> children;

    glm::mat4 local_transform;
    glm::mat4 world_transform;

    void refresh_transform(const glm::mat4& parentMatrix)
    {
        world_transform = parentMatrix * local_transform;
        for (auto c : children) {
            c->refresh_transform(world_transform);
        }
    }
 
    virtual void Draw(const glm::mat4& top_matrix, DrawContext& ctx)
    {
        // draw children
        for (auto& c: children) {
            c->Draw(top_matrix, ctx);
        }
    }
};


struct RenderObject {
    uint32_t index_count;
    uint32_t first_index;
    VkBuffer index_buffer;

    MaterialInstance* material;

    glm::mat4 transform;
    VkDeviceAddress vertex_buffer_address;
};

struct DrawContext {
	std::vector<RenderObject> opaque_surfaces;
};

struct MeshNode : public Node {
	std::shared_ptr<MeshAsset> mesh;

	virtual void Draw(const glm::mat4& top_matrix, DrawContext& ctx) override;
};
