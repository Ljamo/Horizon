#pragma once

#include "Horizon.h"

using namespace Horizon;

class ComputeLayer : public Layer
{
public:
	ComputeLayer();
	virtual ~ComputeLayer() = default;

	virtual void OnAttach() override;
	virtual void OnDetach() override;

	void OnUpdate(Timestep ts) override;
	virtual void OnImGuiRender() override;
	void OnEvent(Event& e) override;
private:
	RayTracingCamera m_CameraController;

	// Temp
	Ref<VertexArray> m_SquareVA;
	Ref<Shader> m_ComputeShader;
	Ref<Framebuffer> m_Framebuffer;

	Ref<Texture2D> m_ScreenTex;

	glm::vec2 m_ViewportPanelSize = { 0.0f, 0.0f };

	long double m_Time = 1.0;

	Horizon::Application& m_App = Horizon::Application::Get();
};
