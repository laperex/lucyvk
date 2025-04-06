// #include "materials.h"
// #include "lucyvk/create_info.h"
// #include "renderer.h"
// #include "device.h"

// void GLTFMetallic_Roughness::build_pipelines(const lvk_device& device) {
// 	lvk_shader_module frag_shader = device.create_shader_module("");
// 	lvk_shader_module vert_shader = device.create_shader_module("");


// 	VkPushConstantRange matrixRange = {
// 		.stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
// 		.offset = 0,
// 		.size = sizeof(GPUDrawPushConstants),
// 	};
	
// 	lvk_descriptor_set_layout material_layout = device.create_descriptor_set_layout({
// 		lvk::info::descriptor_set_layout_binding(0, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1),
// 		lvk::info::descriptor_set_layout_binding(1, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1),
// 		lvk::info::descriptor_set_layout_binding(2, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1),
// 	});

// 	// VkDescriptorSetLayout layouts[] = { engine->_gpuSceneDataDescriptorLayout,
//     //     materialLayout };

// 	// VkPipelineLayoutCreateInfo mesh_layout_info = vkinit::pipeline_layout_create_info();
// 	// mesh_layout_info.setLayoutCount = 2;
// 	// mesh_layout_info.pSetLayouts = layouts;
// 	// mesh_layout_info.pPushConstantRanges = &matrixRange;
// 	// mesh_layout_info.pushConstantRangeCount = 1;

// 	// VkPipelineLayout newLayout;
// 	// VK_CHECK(vkCreatePipelineLayout(engine->_device, &mesh_layout_info, nullptr, &newLayout));

//     // opaquePipeline.layout = newLayout;
//     // transparentPipeline.layout = newLayout;

// 	// // build the stage-create-info for both vertex and fragment stages. This lets
// 	// // the pipeline know the shader modules per stage
// 	// PipelineBuilder pipelineBuilder;
// 	// pipelineBuilder.set_shaders(meshVertexShader, meshFragShader);
// 	// pipelineBuilder.set_input_topology(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
// 	// pipelineBuilder.set_polygon_mode(VK_POLYGON_MODE_FILL);
// 	// pipelineBuilder.set_cull_mode(VK_CULL_MODE_NONE, VK_FRONT_FACE_CLOCKWISE);
// 	// pipelineBuilder.set_multisampling_none();
// 	// pipelineBuilder.disable_blending();
// 	// pipelineBuilder.enable_depthtest(true, VK_COMPARE_OP_GREATER_OR_EQUAL);

// 	// //render format
// 	// pipelineBuilder.set_color_attachment_format(engine->_drawImage.imageFormat);
// 	// pipelineBuilder.set_depth_format(engine->_depthImage.imageFormat);

// 	// // use the triangle layout we created
// 	// pipelineBuilder._pipelineLayout = newLayout;

// 	// // finally build the pipeline
//     // opaquePipeline.pipeline = pipelineBuilder.build_pipeline(engine->_device);

// 	// // create the transparent variant
// 	// pipelineBuilder.enable_blending_additive();

// 	// pipelineBuilder.enable_depthtest(false, VK_COMPARE_OP_GREATER_OR_EQUAL);

// 	// transparentPipeline.pipeline = pipelineBuilder.build_pipeline(engine->_device);
	
// 	// vkDestroyShaderModule(engine->_device, meshFragShader, nullptr);
// 	// vkDestroyShaderModule(engine->_device, meshVertexShader, nullptr);
// }

// // void GLTFMetallic_Roughness::clear_resources() {
	
// // }

// // MaterialInstance GLTFMetallic_Roughness::write_material(MaterialPass pass, const MaterialResources& resources, lvk_descriptor_allocator_growable& descriptor_allocator) {
	
// // }

#include "lucyvk/materials.h"

void MeshNode::Draw(const glm::mat4& top_matrix, DrawContext& ctx) {
	
}

