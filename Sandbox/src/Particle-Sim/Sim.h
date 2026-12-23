#pragma once

#include "Horizon.h"
#include <glm\glm.hpp>
#include <vector>

class Sim
{
public:
	Sim(glm::vec3 domainDimensions, glm::ivec3 numParticles);

	void OnUpdate(Horizon::Timestep ts);

	const std::vector<glm::vec3>& GetParticles() const { return m_Positions; }

	glm::vec3& GetRefPoint() { return m_ReferencePos; }
	float GetRefDensity() { return m_RefDensity; }
	float& GetSmoothingRadius() { return m_SmoothingRadius; }
	bool& GetPausedState() { return m_IsPaused; }
	float& GetParticleSpacing() { return m_ParticleSpacing; }

	glm::vec3& GetDomainSize() { return m_DomainDimensions; }
	glm::ivec3& GetNumParticlesAxis() { return m_NumParticles; }

	void RespawnParticles();

	void SetGravity(glm::vec3 g) { m_Gravity = g; }
	glm::vec3& GetGravity() { return m_Gravity; }
	bool& GetGravityState() { return m_HasGravity; }

	float& GetTargetDensity() { return m_TargetDensity; }
	float& GetPressureMultiplier() { return m_PressureMultiplier; }
	float& GetNearPressureMultiplier() { return m_NearPressureMultiplier; }
	float& GetDT() { return m_DT; }
	void OnMouseEvent(Horizon::Event& e);

	float& GetInteractionRadius() { return m_InteractionRadius; }
	float& GetInteractionStrength() { return m_InteractionStrength; }
	int& GetSteps() { return m_SubSteps; }
	float& GetViscosity() { return m_ViscosityStrength; }
private:
	void SpawnParticles();
	bool CheckBounds(int i);
	float CalculateDensity(const glm::vec3& pos);
	float CalculateNearDensity(const glm::vec3& pos);
	float CalculateDistanceFromParticle(int i, int j);
	float CalculateDistanceFromParticle(int i, const glm::vec3& pos);
	float CalculateDistanceFromParticle(const glm::vec3& uPos, const glm::vec3& vPos);
	float SmoothingKernel(float radius, float dist);
	float NearSmoothingKernel(float radius, float dist);
	float SmoothingKernelDerivative(float radius, float dist);
	float CalculateProperty(const glm::vec3& pos);
	glm::vec3 CalculatePressureForce(int index);
	void UpdateDensities();
	float ConvertDensityToPressure(float density);
	glm::vec2 ConvertDensityToPressure(float density, float nearDensity);
	float CalculateSharedPressure(float densityA, float densityB);
	float CalculateSharedPressure(float densityA, float densityB, float nearDensityA, float nearDensityB);
	void UpdateSpatialLookup();
	uint32_t HashCell(int x, int y, int z);
	uint32_t GetKeyFromHash(uint32_t hash);
	glm::ivec3 PositionToCellCoord(glm::vec3 point);
	void ForEachPointInRadius(const glm::vec3& point, std::function<void(int)> callback);
	glm::vec3 RandomVec3();
	glm::vec2 ScreenToWorld(float mouseX, float mouseY);
	glm::vec2 InteractionForce(const glm::vec2& inputPos, int index);
	glm::vec3 CalculateViscosityForce(int pIndex);

	float NearSmoothingKernelDerivative(float radius, float dist);
	float CalculateSharedNearPressure(float nearDensityA, float nearDensityB);

	void Step(float dt);
private:
	int m_SubSteps = 4;
	int m_ParticleCount;

	std::vector<glm::vec3> m_Positions;
	std::vector<glm::vec3> m_PredictedPositions;
	std::vector<glm::vec3> m_Velocities;
	std::vector<glm::vec3> m_Accelerations;
	std::vector<float> m_Properties;
	std::vector<float> m_Densities;
	std::vector<float> m_NearDensities;
	glm::vec3 m_DomainDimensions;
	glm::ivec3 m_NumParticles;

	glm::vec3 m_Gravity = glm::vec3(0.0, -9.8f, 0.0f);
	float m_FrictionCoef = 0.7f;
	float m_ParticleSpacing = 0.2f;

	const float m_Mass = 1.0f;
	float m_SmoothingRadius = 0.3f;
	glm::vec3 m_ReferencePos = glm::vec3(0.0f);
	float m_RefDensity;
	bool m_IsPaused = true;
	bool m_HasGravity = true;

	float m_TargetDensity = 1.5f;
	float m_PressureMultiplier = 2.0f;
	float m_NearPressureMultiplier = 2.0f;

	std::vector<uint32_t> m_SpacialLookup;
	std::vector<uint32_t> m_CellKeys;
	std::vector<int> m_StartIndices;

	float m_DT = 120.0f;

	float m_InteractionRadius = 5.0f;
	float m_InteractionStrength = 10.0f;

	float m_ViscosityStrength = 0.075f;

	std::vector<int> m_Indices;
	//std::vector<int> indices(m_ParticleCount);
	//std::iota(indices.begin(), indices.end(), 0);
};