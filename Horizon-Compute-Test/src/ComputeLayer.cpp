#include "ComputeLayer.h"
#include "imgui/imgui.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <Horizon/Renderer/3D/RayRenderer.cpp>

//-------------------------------------------------------------------


ComputeLayer::ComputeLayer()
	: Layer("EditorLayer"), m_CameraController(1280.0f / 720.0f)
{
	HZ_SET_ALT();
	HZ_WARN("Set renderer to alt");
}

void ComputeLayer::OnAttach()
{
    m_ComputeShader = Shader::Create("assets/shaders/compute.glsl");

    FramebufferSpecification specs;
    specs.Width = 1280;
    specs.Height = 720;
    m_Framebuffer = Framebuffer::Create(specs); // display target only, feeds ImGui viewport

    // isFloatTex = true -> GL_RGBA32F, immutable storage, matches compute shader's image2D format
    m_ScreenTex = Texture2D::Create(specs.Width, specs.Height, true);

    // binding slot 0 matches `layout(rgba32f, binding = 0) uniform image2D screen;` in compute.glsl
    m_ComputeShader->AttachStorageImage(m_ScreenTex, 0);
}

void ComputeLayer::OnDetach()
{
}

void ComputeLayer::OnUpdate(Timestep ts)
{
	HZ_PROFILE_SCOPE("EditorLayer::OnUpdate");

	{
		HZ_PROFILE_SCOPE("CameraController::OnUpdate");
		m_CameraController.OnUpdate(ts);
	}

	{
		HZ_PROFILE_SCOPE("Compute Dispatch");
		m_ComputeShader->Bind();
		// If your compute.glsl needs uniforms (camera pos, time, etc.), set them here,
		// between Bind() and Dispatch() — e.g.:
		// m_ComputeShader->SetFloat("u_Time", (float)m_Time);
		m_ComputeShader->Dispatch();
	}

	{
		HZ_PROFILE_SCOPE("Renderer Prep");
		m_Framebuffer->Bind();
		RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
		RenderCommand::Clear();
	}

	{
		HZ_PROFILE_SCOPE("Renderer Draw");
		RayRenderer::BeginScene(m_CameraController.GetCamera(), m_App.GetDimensions(), m_Time);
		RayRenderer::BindAccumTexture(m_ScreenTex, 0); // reads m_ScreenTex, draws fullscreen quad

		m_Framebuffer->Unbind();
	}

	m_Time += ts;
}
	
void ComputeLayer::OnImGuiRender()
{
	ImGui::DockSpaceOverViewport();
	// Settings
	{
		ImGui::Begin("Settings");
		// // ImGui::ColorEdit4("Square Color", glm::value_ptr(m_SquareColor));
		// 
		// 
		// auto stats = Renderer2D::GetStats();
		// ImGui::Text("Renderer2D Stats:");
		// 
		// ImGui::Text("Draw Calls: %d", stats.DrawCalls);
		// ImGui::Text("Quad Count: %d", stats.QuadCount);
		// ImGui::Text("Vertices Count: %d", stats.GetTotalVertexCount());
		// ImGui::Text("Indices Count: %d", stats.GetTotalIndexCount());
		// 
		// 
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
