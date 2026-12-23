#include "EditorLayer.h"
#include "imgui/imgui.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//-------------------------------------------------------------------

namespace Horizon
{


	ComputeLayer::ComputeLayer()
		: Layer("EditorLayer"), m_CameraController(1280.0f / 720.0f)
	{
		HZ_SET_2D();
	}
	
	void ComputeLayer::OnAttach()
	{
		m_CheckerboardTexture = Texture2D::Create("assets/textures/Checkerboard.png");
	
		FramebufferSpecification specs;
		specs.Width = 1280;
		specs.Height = 720;
	
		m_Framebuffer = Framebuffer::Create(specs);
	}

	// void RayRenderer::Init()
	// {
	// 	HZ_PROFILE_FUNCTION();
	// 
	// 	s_RayRenderData.QuadVertexArray = VertexArray::Create();
	// 
	// 	s_RayRenderData.VertexBufferPtr = &s_RayRenderData.QuadVertices;
	// 
	// 	s_RayRenderData.QuadVertexBuffer = VertexBuffer::Create(sizeof(s_RayRenderData.QuadVertices));
	// 	s_RayRenderData.QuadVertexBuffer->SetLayout({
	// 		{ ShaderDataType::Float2, "a_Position" }
	// 		//{ ShaderDataType::Float, "a_AspectRatio" }
	// 		});
	// 	s_RayRenderData.QuadVertexArray->AddVertexBuffer(s_RayRenderData.QuadVertexBuffer);
	// 
	// 	unsigned int QuadIndices[6] = {
	// 		0, 1, 2,
	// 		2, 3, 0
	// 	};
	// 
	// 	Ref<IndexBuffer> quadIB = IndexBuffer::Create(QuadIndices, 6);
	// 	s_RayRenderData.QuadVertexArray->SetIndexBuffer(quadIB);
	// 
	// 
	// 	//s_RayRenderData.RayShader = Shader::Create("assets/shaders/RayShader.glsl");
	// 	s_RayRenderData.AccumShader = Shader::Create("assets/shaders/AccumShader.glsl");
	// }
	
	void ComputeLayer::OnDetach()
	{
	}

	void ComputeLayer::OnUpdate(Timestep ts)
	{
		// Update
		HZ_PROFILE_SCOPE("EditorLayer::OnUpdate");
	
		{
			HZ_PROFILE_SCOPE("CameraController::OnUpdate");
			m_CameraController.OnUpdate(ts);
		}
	
		// Render
		Renderer2D::ResetStats();
		{
			HZ_PROFILE_SCOPE("Renderer Prep");
			m_Framebuffer->Bind();
			RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
			RenderCommand::Clear();
		}
	
		{
			static float rotation = 0.0f;
			rotation += ts * 20.0f;
			HZ_PROFILE_SCOPE("Renderer Draw");
			Renderer2D::BeginScene(m_CameraController.GetCamera());
			Renderer2D::DrawRotatedQuad({ 1.0f, 0.0f }, { 0.8f, 0.8f }, -45.0f, {0.8f, 0.2f, 0.3f, 1.0f});
			Renderer2D::DrawQuad({ -1.0f, 0.0f }, { 0.8f, 0.8f }, {0.8f, 0.2f, 0.3f, 1.0f});
			Renderer2D::DrawQuad({ 0.5f, -0.5f }, { 0.5f, 0.75f }, { 0.2f, 0.3f, 0.8f, 1.0f });
			Renderer2D::DrawQuad({ 0.0f, 0.0f, -0.1f }, { 20.0f, 20.0f }, m_CheckerboardTexture, 10.0f);
			Renderer2D::DrawRotatedQuad({ -2.0f, 0.0f, 0.0f }, { 1.0f, 1.0f }, rotation, m_CheckerboardTexture, 20.0f);
			Renderer2D::EndScene();
	
			 // Renderer2D::BeginScene(m_CameraController.GetCamera());
			 for (float y = -5.0f; y <= 5.0f; y ++)
			 {
			 	for (float x = -5.0f; x <= 5.0f; x ++)
			 	{	
			 		float bx = (x + 5.0f) / 10;
			 		float by = (y + 5.0f) / 10;
			 		Renderer2D::DrawQuad({ x, y, 0.0f }, { 0.8f, 0.8f }, { bx, by, bx * by, 0.5f});
			 	}
			 }
	
			//Renderer2D::BeginScene(m_CameraController.GetCamera());
			//Renderer2D::DrawQuad({ 0.0f, 0.0f, -0.1f }, { 1.0f, 1.0f }, m_SpriteSheet);
			
			Renderer2D::EndScene();
			m_Framebuffer->Unbind();
	
		}
	
	}
	
	void ComputeLayer::OnImGuiRender()
	{
		ImGui::DockSpaceOverViewport();
		// Settings
		{
			ImGui::Begin("Settings");
			ImGui::ColorEdit4("Square Color", glm::value_ptr(m_SquareColor));
	
	
			auto stats = Renderer2D::GetStats();
			ImGui::Text("Renderer2D Stats:");
	
			ImGui::Text("Draw Calls: %d", stats.DrawCalls);
			ImGui::Text("Quad Count: %d", stats.QuadCount);
			ImGui::Text("Vertices Count: %d", stats.GetTotalVertexCount());
			ImGui::Text("Indices Count: %d", stats.GetTotalIndexCount());
	
	
			ImGui::End();
		}

		// VIEWPORT
		{
			ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
			ImGui::Begin("Viewport");
			ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
			if (m_ViewportPanelSize != *((glm::vec2*)&viewportPanelSize))
			{
				m_ViewportPanelSize = { (uint32_t)viewportPanelSize.x, (uint32_t)viewportPanelSize.y};
				m_Framebuffer->Resize(m_ViewportPanelSize.x, m_ViewportPanelSize.y);

				m_CameraController.OnResize(m_ViewportPanelSize.x, m_ViewportPanelSize.y);
			}
			uint32_t texId = m_Framebuffer->GetColorAttachmenetRendererID();
			ImGui::Image((void*)texId, ImVec2{ m_ViewportPanelSize.x, m_ViewportPanelSize.y }, ImVec2{ 0,1 }, ImVec2{ 1,0 });
			ImGui::End();
			ImGui::PopStyleVar();
		}
	
	}
	
	void ComputeLayer::OnEvent(Event& e)
	{
		m_CameraController.OnEvent(e);
	}
}