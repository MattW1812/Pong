#include "Renderer.h"

#include <GL/glew.h>

namespace Pong
{
	std::vector<RenderData> Renderer::s_RenderData;

	bool Renderer::BeginFrame()
	{
		glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		return true;
	}

	void Renderer::EndFrame()
	{
		//// Clear the screen
		//glClearColor(1.0f, 0.0f, 0.0f, 0.0f);
		//glClear(GL_COLOR_BUFFER_BIT);

		//// Loop through submited geometry and render it
		//for (const RenderData& data : s_RenderData)
		//{
		//	data.Shader->Bind();
		//	data.VertexArray->Bind();
		//	glDrawElements(GL_TRIANGLES, data.VertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);
		//}
	}

	void Renderer::Draw(uint32_t indicesCount)
	{
		glDrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, nullptr);
	}

	//void Renderer::Submit(const std::shared_ptr<VertexArray>& vertexArray, const std::shared_ptr<Shader>& shader)
	//{
	//	/*RenderData data = { vertexArray, shader };
	//	s_RenderData.push_back(data);*/

	//	shader->Bind();
	//	vertexArray->Bind();
	//	glDrawElements(GL_TRIANGLES, vertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);
	//}
}