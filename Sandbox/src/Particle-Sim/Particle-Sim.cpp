#include "Particle-Sim.h"
#include "imgui/imgui.h"


ParticleSim::ParticleSim()
	: Layer("ParticleSim"), m_CameraController(1280.0f / 720.0f, 75.0f, true)
{
	HZ_TRACE("Set 3D renderer");
	HZ_SET_3D();
	HZ_ENABLE_INSTANCING_3D();
}


void ParticleSim::OnAttach()
{
	//Horizon::Ref<Horizon::Circle> mesh = Horizon::CreateRef<Horizon::Circle>(0.0f, 0.0f, 0.05f, 4);
	Horizon::Ref<Horizon::Circle> mesh2 = Horizon::CreateRef<Horizon::Circle>(0.0f, 0.0f, 1.0f, 10);
	Horizon::Ref<Horizon::UVSphere> mesh = Horizon::CreateRef<Horizon::UVSphere>(5, 5, 0.025f);

	Horizon::Ref<Horizon::Texture2D> tex = Horizon::Texture2D::Create(1, 1);
	uint32_t redColour = 0xFF0000FF;
	tex->SetData(&redColour, sizeof(uint32_t));
		
	mesh2->AddTexture(tex);

	m_ParticleObject = Horizon::CreateRef<Horizon::Object>(mesh);
	m_ReferenceObject = Horizon::CreateRef<Horizon::Object>(mesh2);

	m_CameraController.SetFlySpeed(30.0f);

	glm::vec3 dim = glm::vec3(16.0f, 9.0f, 10.0f);

	glm::ivec3 numParticles = glm::ivec3(10, 10, 1);
	glm::vec3 domainSize = dim;
	m_Simulation = Horizon::CreateRef<Sim>(domainSize, numParticles);

	m_Gravity = m_Simulation->GetGravity();
	float p = (dim.x / 2.0f) / glm::tan(glm::radians(75.0f / 2));

	m_CameraController.SetPosition({ dim.x / 2.0f, dim.y / 2.0f, p + (0.05f * p)});
}

void ParticleSim::OnDetach()
{

}

void ParticleSim::OnUpdate(Horizon::Timestep ts)
{
	PROFILE_SCOPE("ParticleSim::OnUpdate");

	{
		PROFILE_SCOPE("Sim update");
		m_Simulation->OnUpdate(ts);
	}

	{
		HZ_PROFILE_SCOPE("CameraController::OnUpdate");
		m_CameraController.OnUpdate(ts);
	}

	Horizon::Renderer3D::ResetStats();
	{
		HZ_PROFILE_SCOPE("Renderer Prep");
		Horizon::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
		Horizon::RenderCommand::Clear();
	}

	{
		Horizon::Renderer3D::BeginScene(m_CameraController.GetCamera());
		{
			PROFILE_SCOPE("ParticleSim::DrawMesh");

			float size = m_Simulation->GetSmoothingRadius();
			Horizon::Renderer3D::DrawObject(m_ReferenceObject, m_Simulation->GetRefPoint(), { 0.0f, 0.0f, 0.0f }, { size, size, size });


			Horizon::Renderer3D::DrawInstanced(m_ParticleObject, m_Simulation->GetParticles());
			// for (const auto& p : m_Simulation->GetParticles())
			// {
			// 	Horizon::Renderer3D::DrawObject(m_ParticleObject, p, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f });
			// }
		}

		Horizon::Renderer3D::EndScene();
	}
}


void ParticleSim::OnImGuiRender()
{
	HZ_PROFILE_SCOPE();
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

	auto stats = Horizon::Renderer3D::GetStats();
	ImGui::Text("Renderer3D Stats:");
	ImGui::Text("Draw Calls: %d", stats.DrawCalls);
	ImGui::Text("Mesh Count: %d", stats.GetTotalMeshCount());
	ImGui::Text("Vertices Count: %d", stats.GetTotalVertexCount());
	ImGui::Text("Indices Count: %d", stats.GetTotalIndexCount());

	ImGui::SliderFloat3("Gravity", &m_Simulation->GetGravity().x, -10.0f, 10.0f);
	ImGui::Checkbox("Enable Gravity", &m_Simulation->GetGravityState());
	ImGui::SliderFloat3("Reference Position", &m_Simulation->GetRefPoint().x, 0.0f, 10.0f);
	if (ImGui::SliderFloat("Particle Spacing", &m_Simulation->GetParticleSpacing(), 0.0f, 5.0f))
	{
		m_Simulation->RespawnParticles();
	}
	if (ImGui::SliderFloat3("Domain Size", &m_Simulation->GetDomainSize().x, 0.0f, 20.0f))
	{
		m_Simulation->RespawnParticles();
	}
	if (ImGui::SliderInt3("Particle Count", &m_Simulation->GetNumParticlesAxis().x, 1, 100))
	{
		m_Simulation->RespawnParticles();
	}
	ImGui::Text("Density Count: %lf", m_Simulation->GetRefDensity());
	ImGui::SliderFloat("Smoothing Radius", &m_Simulation->GetSmoothingRadius(), 0.0f, 3.0f);
	ImGui::SliderFloat("Target Density", &m_Simulation->GetTargetDensity(), 0.0f, 200.0f);
	ImGui::SliderFloat("Pressure Multiplier", &m_Simulation->GetPressureMultiplier(), 0.0f, 30.0f);
	ImGui::SliderFloat("Near Pressure Multiplier", &m_Simulation->GetNearPressureMultiplier(), -30.0f, 30.0f);
	ImGui::SliderFloat("Timestep", &m_Simulation->GetDT(), 30.0f, 200.0f);
	ImGui::SliderFloat("Interaction Strength", &m_Simulation->GetInteractionStrength(), 0.0f, 200.0f);
	ImGui::SliderFloat("Interaction Radius", &m_Simulation->GetInteractionRadius(), 0.0f, 30.0f);
	ImGui::SliderFloat("Viscosity", &m_Simulation->GetViscosity(), 0.0f, 3.0f);
	ImGui::SliderInt("Steps Per Frame", &m_Simulation->GetSteps(), 1, 5);
	ImGui::Checkbox("Paused", &m_Simulation->GetPausedState());

	ImGui::End();
}

void ParticleSim::OnEvent(Horizon::Event & e)
{
	m_CameraController.OnEvent(e);
	m_Simulation->OnMouseEvent(e);
}