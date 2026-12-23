#pragma once

#include "Horizon.h"
#include "Horizon/Core/../Renderer/Model/BaseMeshes.h"
#include "../Timer.h"

#include "Sim.h"


class ParticleSim : public Horizon::Layer
{
public:
	ParticleSim();
	virtual ~ParticleSim() = default;

	virtual void OnAttach() override;
	virtual void OnDetach() override;

	void OnUpdate(Horizon::Timestep ts) override;
	virtual void OnImGuiRender() override;
	void OnEvent(Horizon::Event& e) override;
private:

private:

	Horizon::PerspectiveCameraController m_CameraController;

	Horizon::Ref<Horizon::Object> m_ParticleObject;
	Horizon::Ref<Horizon::Object> m_ReferenceObject;


	struct ProfileResult
	{
		const char* Name;
		float Time;
	};

	std::vector<ProfileResult> m_ProfileResults;

	Horizon::Ref<Sim> m_Simulation;
	glm::vec3 m_Gravity;
};