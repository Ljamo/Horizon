#include "RayRendering.h"
#include "imgui/imgui.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "../Timer.h"

#include <GLFW/include/GLFW/glfw3.h>
#include <Horizon/Renderer/3D/RayRenderer.cpp>

RayRendering::RayRendering()
	: Layer("RayRendering"), m_CameraController(1280.0f / 720.0f, 75.0f)
{
	HZ_TRACE("Set alternative renderer");
	HZ_SET_ALT();
}

void RayRendering::OnAttach()
{
	m_Spheres.push_back({ glm::vec3(0.0, 0.0, 0), 0.5f, glm::vec3(1,0,1), 0.1f });
	m_Spheres.push_back({ glm::vec3(0.0, 1.0, -5.0), 3.0f, glm::normalize(glm::vec3(51,77,255)), 0.1f });
	m_Spheres.push_back({ glm::vec3(0.0, -10.0, -3.0 + 18.0f), 9.0f, glm::vec3(0,1,0), 0.1f });
	m_Spheres.push_back({ glm::vec3(-2.0f, 0.0f, -4.0f), 1.0f, glm::vec3(1,1,0), 0.1f }); // yellow left
	m_Spheres.push_back({ glm::vec3(2.0f, 0.0f, -4.0f), 1.0f, glm::vec3(0,1,1), 0.1f });  // cyan right
	m_Spheres.push_back({ glm::vec3(0.0f, 2.0f, -5.0f), 1.0f, glm::vec3(1,0,1), 0.1f });  // magenta top
	m_Spheres.push_back({ glm::vec3(0.0f, -1.5f, -2.0f), 0.5f, glm::vec3(1,1,1), 0.1f }); // small white near bottom
	m_Spheres.push_back({ glm::vec3(-3.0f, -9.0f, 0.0f), 8.0f, glm::vec3(0.5f,0.25f,0.0f), 0.1f }); // big brown ground offset
	
	//m_Spheres.push_back({ glm::vec3(2,1,0), 0.5f, glm::vec3(0,1,0), 0.0f });

	// Upload to GPU
	m_GPUDataBuffer->SetData(m_Spheres.data(), (uint32_t)(m_Spheres.size() * sizeof(Sphere)));
	m_GPUDataBuffer->Bind();

	Horizon::FramebufferSpecification specs;
	specs.Width = 1280;
	specs.Height = 720;

	m_SceneBuffer = Horizon::Framebuffer::Create(specs);
	m_AccumulateBuffer = Horizon::Framebuffer::Create(specs);

	m_PrevTex = Horizon::Texture2D::Create(specs.Width, specs.Height);
	//uint32_t whiteTextureData = 0xffffffff;
	//m_PrevTex->SetData(&whiteTextureData, sizeof(uint32_t) * specs.Width * specs.Height);

	// m_PrevTex = Horizon::Texture2D::Create(specs.Width, specs.Height);
	// m_CurrTex = Horizon::Texture2D::Create(specs.Width, specs.Height);
}

void RayRendering::OnDetach()
{
    

}

// current texture = 0
// previous texture = 1

void RayRendering::AccumulateImage()
{
	if (!isAccumulating)
		m_BufferStage = 0;

	// later render to a texture for accum as the buffer gets cleared after every far
	if (m_BufferStage == 0)
	{

		m_AccumulateBuffer->Bind();
		Horizon::RenderCommand::Clear();

		// bind shader + bind scene texture + draw fullscreen quad
		Horizon::RayRenderer::BindAccum(m_SceneBuffer, m_SceneBuffer, 1, 0);
		m_AccumulateBuffer->Unbind();
		if (isAccumulating)
			m_BufferStage = 1;

	}
	if (m_BufferStage == 1 && isAccumulating)
	{

		m_AccumulateBuffer->Bind();
		Horizon::RenderCommand::Clear();

		// bind shader + bind scene texture + draw fullscreen quad
		Horizon::RayRenderer::BindAccum(m_SceneBuffer, m_PrevTex, 1, 0);
		m_AccumulateBuffer->Unbind();
		m_AccumulateBuffer->TransferDataToTex(m_PrevTex);

	}

	//m_PrevTex = m_AccumulateBuffer->GetColorAttachmenetRendererID();
}

void RayRendering::OnUpdate(Horizon::Timestep ts)
{
	// Update
	PROFILE_SCOPE("RayRenderering::OnUpdate");
	{
		HZ_PROFILE_SCOPE("CameraController::OnUpdate");
		m_CameraController.OnUpdate(ts);
	}

	// Render
	//Horizon::RayRenderer::ResetStats();
	{
		HZ_PROFILE_SCOPE("Renderer Prep");
		m_SceneBuffer->Bind();
		Horizon::RenderCommand::Clear();
		Horizon::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
	}

	// Renderer the image to a buffer before accumulation

	Horizon::RayRenderer::BeginScene(m_CameraController.GetCamera(), m_App.GetDimensions(), m_Time);
	
	Horizon::RayRenderer::EndScene();

	m_SceneBuffer->Unbind();

	// Accumulate the rendered image

	// if (!m_CameraController.GetMovingState())
	AccumulateImage();


	m_Time += ts;
}


void RayRendering::OnImGuiRender()
{
	HZ_PROFILE_SCOPE();
	ImGui::DockSpaceOverViewport();
	ImGui::Begin("Settings");

	for (auto& result : m_ProfileResults)
	{
		char label[50];
		strcpy(label, "%.3fms ");
		strcat(label, result.Name);
		ImGui::Text(label, result.Time);
		if (result.Name == "Sandbox3D::OnUpdate")
		{
			float fpsValue = 1000 / result.Time;
			std::string fps = "FPS: " + std::to_string(fpsValue);
			ImGui::Text("%s", fps.c_str());
		}
	}
	m_ProfileResults.clear();

	ImGui::Text("Test");

	ImGui::Checkbox("Accumulate", &isAccumulating);

	ImGui::End();

	// VIEWPORT
	{
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
		ImGui::Begin("Viewport");
		ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
		if (m_ViewportPanelSize != *((glm::vec2*)&viewportPanelSize))
		{
			m_ViewportPanelSize = { (uint32_t)viewportPanelSize.x, (uint32_t)viewportPanelSize.y };
			// m_AccumulateBuffer->Resize(m_ViewportPanelSize.x, m_ViewportPanelSize.y);
			m_SceneBuffer->Resize(m_ViewportPanelSize.x, m_ViewportPanelSize.y);
			m_AccumulateBuffer->Resize(m_ViewportPanelSize.x, m_ViewportPanelSize.y);
			Horizon::Ref<Horizon::Texture2D> newTex = Horizon::Texture2D::Create((uint32_t)viewportPanelSize.x, (uint32_t)viewportPanelSize.y);
			m_PrevTex.swap(newTex);

			// m_PrevTex->Resize(m_ViewportPanelSize.x, m_ViewportPanelSize.y);
			// m_CurrTex->Resize(m_ViewportPanelSize.x, m_ViewportPanelSize.y);

			m_CameraController.OnResize(m_ViewportPanelSize.x, m_ViewportPanelSize.y);
		}
		if (m_CameraController.GetMovingState())
		{
			Horizon::Ref<Horizon::Texture2D> newTex = Horizon::Texture2D::Create((uint32_t)viewportPanelSize.x, (uint32_t)viewportPanelSize.y);
			m_PrevTex.swap(newTex);
		}

		uint32_t texId = m_AccumulateBuffer->GetColorAttachmenetRendererID();

		ImGui::Image((void*)texId, ImVec2{ m_ViewportPanelSize.x, m_ViewportPanelSize.y }, ImVec2{ 0,1 }, ImVec2{ 1,0 });
		ImGui::End();
		ImGui::PopStyleVar();
	}

}

void RayRendering::OnEvent(Horizon::Event& e)
{
	m_CameraController.OnEvent(e);
};