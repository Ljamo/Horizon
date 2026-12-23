#include "hzpch.h"
#include "RayRenderer.h"

#include "../VertexArray.h"
#include "../Shader.h"
#include "../RenderCommand.h"
#include "../Model/Model.h"
#include <glm/gtc/matrix_transform.hpp>

#include <string>

#include <map>

namespace Horizon
{

	struct RayRendererData
	{
		// Ref<Shader> RayShader;
		Ref<Shader> AccumShader;

		Ref<VertexArray> QuadVertexArray;
		Ref<VertexBuffer> QuadVertexBuffer;

		Renderer3D::Statistics Stats;

		glm::mat4 ViewProjection = glm::mat4(1.0f);

		float QuadVertices[8] = {
			// positions (x, y)
			-1.0f, -1.0f,  // bottom left
			 1.0f, -1.0f,  // bottom right
			 1.0f,  1.0f,  // top right
			-1.0f,  1.0f   // top left
		};

		void* VertexBufferPtr = nullptr;

	};

	static RayRendererData s_RayRenderData;

	void RayRenderer::Init()
	{
		HZ_PROFILE_FUNCTION();

		s_RayRenderData.QuadVertexArray = VertexArray::Create();

		s_RayRenderData.VertexBufferPtr = &s_RayRenderData.QuadVertices;

		s_RayRenderData.QuadVertexBuffer = VertexBuffer::Create(sizeof(s_RayRenderData.QuadVertices));
		s_RayRenderData.QuadVertexBuffer->SetLayout({
			{ ShaderDataType::Float2, "a_Position" }
			//{ ShaderDataType::Float, "a_AspectRatio" }
			});
		s_RayRenderData.QuadVertexArray->AddVertexBuffer(s_RayRenderData.QuadVertexBuffer);

		unsigned int QuadIndices[6] = {
			0, 1, 2,
			2, 3, 0 
		};

		Ref<IndexBuffer> quadIB = IndexBuffer::Create(QuadIndices, 6);
		s_RayRenderData.QuadVertexArray->SetIndexBuffer(quadIB);


		//s_RayRenderData.RayShader = Shader::Create("assets/shaders/RayShader.glsl");
		s_RayRenderData.AccumShader = Shader::Create("assets/shaders/AccumShader.glsl");
	}

	void RayRenderer::Shutdown()
	{

	}

	void RayRenderer::BeginScene(const PerspectiveCamera& camera, glm::vec2 dimensions, float time)
	{
		// s_RayRenderData.RayShader->Bind();
		// s_RayRenderData.ViewProjection = camera.GetViewProjectionMatrix();
		// s_RayRenderData.RayShader->SetFloat("u_AspectRatio", camera.GetAspectRatio());
		// s_RayRenderData.RayShader->SetFloat("u_Time", time);
		// s_RayRenderData.RayShader->SetFloat2("u_Dimensions", dimensions);
		// s_RayRenderData.RayShader->SetMat4("u_InverseProj", camera.GetInverseProjection());
		// s_RayRenderData.RayShader->SetMat4("u_InverseView", camera.GetInverseView());
		// EndScene();

		s_RayRenderData.AccumShader->Bind();
	}

	void RayRenderer::EndScene()
	{
		HZ_PROFILE_FUNCTION();

		uint32_t dataSize = sizeof(s_RayRenderData.QuadVertices);
		s_RayRenderData.QuadVertexBuffer->SetData(s_RayRenderData.VertexBufferPtr, dataSize);

		RenderCommand::DrawIndexed(s_RayRenderData.QuadVertexArray, 6);
	}

	void RayRenderer::DrawScreenQuad()
	{
		RenderCommand::DrawByGPU(2);
	}

	void RayRenderer::BindAccum(Ref<Framebuffer> crntBuffer, Ref<Framebuffer> prevBuffer, uint32_t crnt = 0, uint32_t prev = 1)
	{
		s_RayRenderData.AccumShader->Bind();
		
		s_RayRenderData.AccumShader->SetInt("u_Crnt", (int)crnt);
		crntBuffer->SetActiveTex((int)crnt);
		s_RayRenderData.AccumShader->SetInt("u_Prev", (int)prev);
		prevBuffer->SetActiveTex((int)prev);
		// s_RayRenderData.AccumShader->SetInt("u_Prev", prev);

		EndScene();
	}

	void RayRenderer::BindAccum(Ref<Framebuffer> crntBuffer, Ref<Texture2D> prevImage, uint32_t crnt = 0, uint32_t prev = 1)
	{
		s_RayRenderData.AccumShader->Bind();

		crntBuffer->SetActiveTex((int)crnt);
		s_RayRenderData.AccumShader->SetInt("u_Crnt", (int)crnt);

		prevImage->Bind();
		s_RayRenderData.AccumShader->SetInt("u_Prev", (int)prev);
		// s_RayRenderData.AccumShader->SetInt("u_Prev", prev);

		EndScene();

	}

	void RayRenderer::BindAccumTexture(Ref<Texture2D> screenTex, uint32_t slot)
	{
		s_RayRenderData.AccumShader->Bind();
		screenTex->Bind(slot);
		s_RayRenderData.AccumShader->SetInt("u_Crnt", (int)slot);
		EndScene();
	}
}