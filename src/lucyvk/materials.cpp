#include "lucyvk/materials.h"

void MeshNode::Draw(const glm::mat4& top_matrix, DrawContext& ctx) {
	glm::mat4 node_matrix = top_matrix * world_transform;

	for (auto& s : mesh->surfaces) {
		ctx.opaque_surfaces.push_back({
			.index_count = s.count,
			.first_index = s.start_index,
			.index_buffer = mesh->mesh_buffers.index_buffer._buffer,
			.material = &s.material->data,
			.transform = node_matrix,
			.vertex_buffer_address = mesh->mesh_buffers.vertex_buffer_address,
		});
	}

	// recurse down
	Node::Draw(top_matrix, ctx);
}

