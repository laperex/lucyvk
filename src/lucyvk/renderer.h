#pragma once

// #include "lucylm/math.hpp"

// #include "lucyvk/mesh.h"
#include "lucyvk/command.h"
#include "lucyvk/device.h"
#include "lucyvk/descriptors.h"
#include "lucyvk/handles.h"
#include "lucyvk/materials.h"
#include "lucyvk/instance.h"
#include "lucyvk/functions.h"
// #include "lucyvk/memory.h"
// #include "lucyvk/synchronization.h"
// #include "lucyvk/types.h"
#include <filesystem>
#include <memory>
#include <vector>

#include <glm/gtc/quaternion.hpp>
// #include "lucyvk/render_pass.h"
// #include "lucyvk/swapchain.h"
// #include "lucyvk/pipeline_manager.h"

#define FRAMES_IN_FLIGHT 2


struct lre_frame {
	lvk_fence render_fence;

	lvk_semaphore present_semaphore;
	lvk_semaphore render_semaphore;

	lvk_command_buffer command_buffer;

	uint32_t swapchain_image_index;

	lvk_image draw_image = {};
	lvk_image_view draw_image_view = {};
	
	lvk_image depth_image = {};
	lvk_image_view depth_image_view = {};
	
	lvk_descriptor_allocator_growable descriptor_allocator;

	lvk_deletor_deque deletion_queue;
};


struct lre_draw_property {
	std::vector<VkFormat> color_format_array;
	VkFormat depth_format;
	VkFormat stencil_format;
};


struct lre_pipeline_registry {
	std::unordered_map<std::string, lvk::config::graphics_pipeline> graphics_pipeline_registry;
	std::unordered_map<std::string, lvk::config::compute_pipeline> compute_pipeline_registry;
};


struct Vertex {
	glm::vec3 position;
	float uv_x;
	glm::vec3 normal;
	float uv_y;
	glm::vec4 color;
};

struct GPUDrawPushConstants {
    glm::mat4 world_matrix;
    VkDeviceAddress vertex_buffer;
};

struct GPUSceneData {
    glm::mat4 view;
    glm::mat4 proj;
    glm::mat4 viewproj;
    glm::vec4 ambient_color;
    glm::vec4 sunlight_direction; // w for sun power
    glm::vec4 sunlight_color;
};



namespace lucy {
	class renderer {
		lre_draw_property draw_property = {};
		lre_frame frame_array[FRAMES_IN_FLIGHT] = {};

		std::vector<std::shared_ptr<MeshAsset>> test_meshes;

		lvk_instance instance;
		lvk_device device;
		lvk_swapchain swapchain;

		lvk_descriptor_allocator_growable global_descriptor_allocator;		
		
		// ----------------------------------------------

		GPUSceneData scene_data;

		lvk_descriptor_set_layout gpu_descriptor_set_layout;
		lvk_descriptor_set_layout single_image_descriptor_set_layout;
		
		lvk_buffer gpu_scene_data_buffer;

		GPUMeshBuffers rectangle;
		lvk_pipeline mesh_pipeline;
		lvk_pipeline_layout mesh_pipeline_layout;
		
		lvk_image white_image;
		lvk_image_view white_image_view;
		lvk_image black_image;
		lvk_image_view black_image_view;
		lvk_image grey_image;
		lvk_image_view grey_image_view;
		lvk_image error_checkerboard_image;
		lvk_image_view error_checkerboard_image_view;

		lvk_sampler default_sampler_linear;
		lvk_sampler default_sampler_nearest;
		
		MaterialInstance default_data;
		GLTFMetallic_Roughness metal_rough_material;
		std::unordered_map<std::string, std::shared_ptr<Node>> loaded_nodes;
		DrawContext main_draw_context;


		void init_pipeline();
		GPUMeshBuffers init_sample_rectangle();

		// ----------------------------------------------
	
		lvk_deletor_deque deletor;


		VkClearValue clear_value[2] = {
			{
				.color = {
					{ 0.0f, 0.0f, 0, 0.0f }
				}
			},
			{
				.depthStencil = {
					.depth = 1.0f
				}
			},
		};
		
		
		struct {
			glm::mat4 projection;
			glm::mat4 view;
			glm::mat4 model;
		} mvp;

		SDL_Window* sdl_window = nullptr;

		GPUMeshBuffers upload_mesh(const std::span<Vertex>& vertices, const std::span<uint32_t>& indices) const;


		lre_frame create_frame(lvk_command_pool&);
		void destroy_frame_images(lre_frame&);
		

		void init_imgui(SDL_Window* sdl_window);
		void draw_imgui(lre_frame& frame);

		void draw_background(lre_frame& frame);
		void draw_geometry(lre_frame& frame);
		
		void update_scene();
	
		bool resize_requested = false;

		void record(lre_frame& frame);
		void submit(const lre_frame& frame);

	public:
		void init(SDL_Window* window);

		renderer();

		void set_projection(const glm::mat4& projection);
		void set_view(const glm::mat4& view);
		void set_model(const glm::mat4& model);

		void update(const bool& is_resized);

		void fn_imgui(const std::function<void(lre_frame&, lvk_device&)>&&);
		void fn_record(const std::function<void(lre_frame&, lvk_device&)>&&);
		void fn_(const std::function<void(lre_frame&, lvk_device&)>&&);
		
		std::optional<std::vector<std::shared_ptr<MeshAsset>>> load_GLTF(std::filesystem::path filePath);
		
		void destroy();
		
		void build_pipelines(GLTFMetallic_Roughness& gltf_metallic_roughness);
		MaterialInstance write_material(GLTFMetallic_Roughness& gltf_metallic_roughness, lvk_descriptor_allocator_growable& descriptor_allocator, GLTFMetallic_Roughness::MaterialResources& resources, MaterialPass pass);
	};
}