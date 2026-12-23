#pragma once

#include "Horizon.h"
#include "Horizon/Renderer/Buffer.h"

class RayRendering : public Horizon::Layer
{
public:
	RayRendering();
	virtual ~RayRendering() = default;

	virtual void OnAttach() override;
	virtual void OnDetach() override;


	void OnUpdate(Horizon::Timestep ts) override;
	virtual void OnImGuiRender() override;
	void OnEvent(Horizon::Event& e) override;
private:
	void AccumulateImage();

	Horizon::RayTracingCamera m_CameraController;

	struct ProfileResult
	{
		const char* Name;
		float Time;
	};

	std::vector<ProfileResult> m_ProfileResults;

	Horizon::Ref<Horizon::StorageBuffer> m_GPUDataBuffer = Horizon::StorageBuffer::Create();
	
	struct Sphere {
		glm::vec3 center;
		float radius;
		glm::vec3 color;
		float roughness; // padding for std430 alignment
	};

	Horizon::Application& m_App = Horizon::Application::Get();

	Horizon::Ref<Horizon::Framebuffer> m_SceneBuffer;
	Horizon::Ref<Horizon::Framebuffer> m_AccumulateBuffer;

	Horizon::Ref<Horizon::Texture2D> m_PrevTex;

	uint8_t m_BufferStage = 0;

	std::vector<Sphere> m_Spheres;

	glm::vec2 m_ViewportPanelSize = { 0.0f, 0.0f };

	long double m_Time = 1.0;

	bool isAccumulating = true;
};
