#include "Sim.h"
#include <algorithm>
#include <execution>
#include <numeric>
#include <cstdlib>
#include <ctime>
#include <glm/ext/vector_relational.hpp>
#include <cfloat>

constexpr double PI = 3.14159265358979323846;

Sim::Sim(glm::vec3 domainDimensions, glm::ivec3 numParticles)
	: m_DomainDimensions(domainDimensions), m_NumParticles(numParticles)
{
	m_ParticleCount = numParticles.x * numParticles.y * numParticles.z;

	m_Indices.resize(m_ParticleCount);
	std::iota(m_Indices.begin(), m_Indices.end(), 0);

	SpawnParticles();
	m_ReferencePos = m_DomainDimensions * (1.0f/2.0f);
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void Sim::OnUpdate(Horizon::Timestep ts)
{
	float dt = 1.0f / m_DT;

	if (!m_IsPaused)
	{
		Step(dt);
	}

	m_RefDensity = CalculateDensity(m_ReferencePos);
}

void Sim::Step(float dt)
{
	if (Horizon::Input::IsMouseButtonPressed(HZ_MOUSE_BUTTON_RIGHT) || Horizon::Input::IsMouseButtonPressed(HZ_MOUSE_BUTTON_LEFT))
	{
		glm::vec2 mouseWorldPos = ScreenToWorld(Horizon::Input::GetMouseX(), Horizon::Input::GetMouseY());

		float dir = 1.0f;

		if (Horizon::Input::IsMouseButtonPressed(HZ_MOUSE_BUTTON_RIGHT))
		{
			dir = 1.0f;
		}
		else if (Horizon::Input::IsMouseButtonPressed(HZ_MOUSE_BUTTON_LEFT))
		{
			dir = -1.0f;
		}

		std::for_each(std::execution::par, m_Indices.begin(), m_Indices.end(),
			[&](int i)
			{
				m_Velocities[i] += glm::vec3(InteractionForce(mouseWorldPos, i), 0.0f) * dt * dir;
			});
	}

	std::for_each(std::execution::par, m_Indices.begin(), m_Indices.end(),
		[&](int i)
		{
			if (m_HasGravity)
				m_Velocities[i] += m_Gravity * dt;
			m_PredictedPositions[i] = m_Positions[i] + m_Velocities[i] * dt;
		});

	UpdateSpatialLookup();

	std::for_each(std::execution::par, m_Indices.begin(), m_Indices.end(),
		[&](int i)
		{
			m_Densities[i] = CalculateDensity(m_PredictedPositions[i]);
			m_NearDensities[i] = CalculateNearDensity(m_PredictedPositions[i]);
		});

	std::for_each(std::execution::par, m_Indices.begin(), m_Indices.end(),
		[&](int i)
		{
			glm::vec3 pressureForce = CalculatePressureForce(i);
			glm::vec3 acceleration = pressureForce / m_Densities[i];
			acceleration += CalculateViscosityForce(i);
			m_Velocities[i] += acceleration * dt;
		});

	std::for_each(std::execution::par, m_Indices.begin(), m_Indices.end(),
		[&](int i)
		{
			m_Positions[i] += m_Velocities[i] * dt;
			CheckBounds(i);
		});
}

bool Sim::CheckBounds(int i)
{
	bool hit = false;
	for (int axis = 0; axis < 3; axis++)
	{
		if (m_Positions[i][axis] >= m_DomainDimensions[axis])
		{
			m_Positions[i][axis] = m_DomainDimensions[axis];
			m_Velocities[i][axis] *= -1 * m_FrictionCoef;
			hit = true;
		}
		else if (m_Positions[i][axis] <= 0)
		{
			m_Positions[i][axis] = 0;
			m_Velocities[i][axis] *= -1 * m_FrictionCoef;
			hit = true;
		}
	}
	return !hit;
}

float Sim::CalculateDensity(const glm::vec3& pos)
{
	float density = 0.0f;
	
	ForEachPointInRadius(pos, [&](int i)
	{
		float dist = CalculateDistanceFromParticle(m_PredictedPositions[i], pos);
		float influence = SmoothingKernel(m_SmoothingRadius, dist);
		density += m_Mass * influence;
	});

	return density;
}

float Sim::CalculateNearDensity(const glm::vec3& pos)
{
	float density = 0.0f;

	ForEachPointInRadius(pos, [&](int i)
		{
			float dist = CalculateDistanceFromParticle(m_PredictedPositions[i], pos);
			float influence = NearSmoothingKernel(m_SmoothingRadius, dist);
			density += m_Mass * influence;
		});

	return density;
}


float Sim::CalculateDistanceFromParticle(int i, int j)
{
	return glm::length(m_Positions[j] - m_Positions[i]);
}

float Sim::CalculateDistanceFromParticle(int i, const glm::vec3& pos)
{
	return glm::length(pos - m_Positions[i]);
}

float Sim::CalculateDistanceFromParticle(const glm::vec3& uPos, const glm::vec3& vPos)
{
	return glm::length(vPos - uPos);
}

float Sim::SmoothingKernel(float radius, float dist)
{
	if (dist >= radius) return 0;

	float volume = PI * pow(radius, 4) / 6;
	return (radius - dist) * (radius - dist) / volume;
}

float Sim::NearSmoothingKernel(float radius, float dist)
{
	if (dist >= radius) return 0;

	float volume = PI * pow(radius, 5) / 6;
	return (radius - dist) * (radius - dist) * (radius - dist) / volume;
}

float Sim::SmoothingKernelDerivative(float radius, float dist)
{
	if (dist >= radius) return 0;

	float scale = 12 / (PI * pow(radius, 4));
	return (dist - radius) * scale;
}

float Sim::CalculateProperty(const glm::vec3& pos)
{
	float property = 0.0f;

	for (int i = 0; i < m_Positions.size(); i++)
	{
		float dist = CalculateDistanceFromParticle(m_Positions[i], pos);
		float influence = SmoothingKernelDerivative(m_SmoothingRadius, dist);
		float density = CalculateDensity(pos);
		property += m_Properties[i] * m_Mass / density * influence;
	}

	return property;
}

float Sim::NearSmoothingKernelDerivative(float radius, float dist)
{
	if (dist >= radius) return 0;

	float scale = 18.0f / (PI * pow(radius, 5));
	return (dist - radius) * (dist - radius) * -scale; // matches sign of SmoothingKernelDerivative
}

float Sim::CalculateSharedNearPressure(float nearDensityA, float nearDensityB)
{
	// Note: near pressure has no target density — it's purely repulsive,
	// always pushing particles apart based on raw near-density (Lague's approach)
	float nearPressureA = nearDensityA * m_NearPressureMultiplier;
	float nearPressureB = nearDensityB * m_NearPressureMultiplier;
	return (nearPressureA + nearPressureB) / 2.0f;
}

glm::vec3 Sim::CalculatePressureForce(int index)
{
	glm::vec3 pressureForce = glm::vec3(0.0f);

	ForEachPointInRadius(m_PredictedPositions[index], [&](int i)
		{
			if (index == i) return;

			float dist = CalculateDistanceFromParticle(m_PredictedPositions[i], m_PredictedPositions[index]);
			glm::vec3 dir = dist <= 0.001f ? RandomVec3() : (m_PredictedPositions[i] - m_PredictedPositions[index]) / dist;

			float slope = SmoothingKernelDerivative(m_SmoothingRadius, dist);
			float nearSlope = NearSmoothingKernelDerivative(m_SmoothingRadius, dist);

			float density = m_Densities[i];
			float nearDensity = m_NearDensities[i];

			float sharedPressure = CalculateSharedPressure(density, m_Densities[index]);
			float sharedNearPressure = CalculateSharedNearPressure(nearDensity, m_NearDensities[index]);

			pressureForce += dir * slope * sharedPressure * m_Mass / density;

			if (nearDensity > 0.0001f)
				pressureForce += dir * nearSlope * sharedNearPressure * m_Mass / nearDensity;
		});

	return pressureForce;
}

void Sim::SpawnParticles()
{
	if (m_DomainDimensions.x <= 0 ||
		m_DomainDimensions.y <= 0 ||
		m_DomainDimensions.z <= 0)
	{
		HZ_ASSERT(false, "Cannot create domain with 0 length");
		return;
	}

	const glm::vec3 spacing(m_ParticleSpacing);

	// Total size of the particle block, so we can center it
	const glm::vec3 blockSize = spacing * (glm::vec3(m_NumParticles) - glm::vec3(1.0f));
	const glm::vec3 origin = m_DomainDimensions * 0.5f - 0.5f * blockSize; // center block in domain

	const size_t total = size_t(m_NumParticles.x) * m_NumParticles.y * m_NumParticles.z;
	m_Positions.reserve(m_Positions.size() + total);
	m_Velocities.reserve(m_Velocities.size() + total);

	for (int x = 0; x < m_NumParticles.x; x++)
	{
		for (int y = 0; y < m_NumParticles.y; y++)
		{
			for (int z = 0; z < m_NumParticles.z; z++)
			{
				glm::vec3 pos = origin + spacing * glm::vec3(x, y, z);
				m_Positions.push_back(pos);
				m_PredictedPositions.push_back(pos);
				m_Velocities.emplace_back(0.0f);
				m_Properties.emplace_back(0.0f);
				m_Densities.emplace_back(0.0f);
				m_NearDensities.emplace_back(0.0f);
			}
		}
	}

	UpdateSpatialLookup();
	UpdateDensities();
}

void Sim::UpdateDensities()
{
	for (int i = 0; i < m_Densities.size(); i++)
	{
		m_Densities[i] = CalculateDensity(m_Positions[i]);
		m_NearDensities[i] = CalculateNearDensity(m_Positions[i]);
	}
}

float Sim::ConvertDensityToPressure(float density)
{
	float densityError = density - m_TargetDensity;
	float pressure = densityError * m_PressureMultiplier;
	return pressure;
}

glm::vec2 Sim::ConvertDensityToPressure(float density, float nearDensity)
{
	float densityError = density - m_TargetDensity;
	float pressure = densityError * m_PressureMultiplier;
	float nearPressure = nearDensity * m_NearPressureMultiplier;
	return glm::vec2(pressure, nearPressure);
}

float Sim::CalculateSharedPressure(float densityA, float densityB)
{
	float pressureA = ConvertDensityToPressure(densityA);
	float pressureB = ConvertDensityToPressure(densityB);
	return (pressureA + pressureB) / 2.0f;
}

// float Sim::CalculateSharedPressure(float densityA, float densityB, float nearDensityA, float nearDensityB)
// {
// 	float pressureA = ConvertDensityToPressure(densityA, nearDensityA);
// 	float pressureB = ConvertDensityToPressure(densityB, nearDensityB);
// 	return (pressureA + pressureB) / 2.0f;
// }

void Sim::UpdateSpatialLookup()
{
	int n = m_ParticleCount;

	m_SpacialLookup.resize(n);
	m_CellKeys.resize(n);
	m_StartIndices.assign(n, INT_MAX);

	for (int i = 0; i < n; i++)
	{
		glm::ivec3 cell = PositionToCellCoord(m_PredictedPositions[i]);
		uint32_t hash = HashCell(cell.x, cell.y, cell.z);
		uint32_t key = GetKeyFromHash(hash);

		m_SpacialLookup[i] = i;
		m_CellKeys[i] = key;
	}

	std::sort(m_SpacialLookup.begin(), m_SpacialLookup.end(),
		[this](uint32_t a, uint32_t b)
		{
			return m_CellKeys[a] < m_CellKeys[b];
		});

	for (int i = 0; i < n; i++)
	{
		uint32_t key = m_CellKeys[m_SpacialLookup[i]];
		uint32_t prevKey = (i == 0) ? UINT32_MAX : m_CellKeys[m_SpacialLookup[i - 1]];

		if (key != prevKey)
			m_StartIndices[key] = i;
	}
}

uint32_t Sim::HashCell(int x, int y, int z)
{
	uint32_t a = (uint32_t)x * 15823;
	uint32_t b = (uint32_t)y * 9737333;
	uint32_t c = (uint32_t)z * 1728971;
	return a + b + c;
}

uint32_t Sim::GetKeyFromHash(uint32_t hash)
{
	return hash % (uint32_t)m_ParticleCount;
}

glm::ivec3 Sim::PositionToCellCoord(glm::vec3 point)
{
	glm::ivec3 cells;
	cells.x = (int)std::floor(point.x / m_SmoothingRadius);
	cells.y = (int)std::floor(point.y / m_SmoothingRadius);
	cells.z = (int)std::floor(point.z / m_SmoothingRadius);
	return cells;
}

void Sim::ForEachPointInRadius(const glm::vec3& point, std::function<void(int)> callback)
{
	glm::ivec3 centre = PositionToCellCoord(point);

	for (int dx = -1; dx <= 1; dx++)
	{
		for (int dy = -1; dy <= 1; dy++)
		{
			for (int dz = -1; dz <= 1; dz++)
			{
				glm::ivec3 cell = centre + glm::ivec3(dx, dy, dz);
				uint32_t hash = HashCell(cell.x, cell.y, cell.z);
				uint32_t key = GetKeyFromHash(hash);

				int startIndex = m_StartIndices[key];
				if (startIndex == INT_MAX)
					continue;

				for (int i = startIndex; i < m_ParticleCount; i++)
				{
					if (m_CellKeys[m_SpacialLookup[i]] != key)
						break;

					int particleIndex = m_SpacialLookup[i];
					callback(particleIndex);
				}
			}

		}

	}
}

glm::vec3 Sim::RandomVec3()
{
	glm::vec3 v(
		(m_NumParticles.x > 1) ? (float)(std::rand() % 200 - 100) : 0.0f,
		(m_NumParticles.y > 1) ? (float)(std::rand() % 200 - 100) : 0.0f,
		(m_NumParticles.z > 1) ? (float)(std::rand() % 200 - 100) : 0.0f
	);

	if (glm::length(v) < 0.0001f)
	{
		// Fallback: pick whichever axis actually has room, in case
		// the random roll landed on all-zero or all axes are locked to 1
		if (m_NumParticles.x > 1) v = glm::vec3(1.0f, 0.0f, 0.0f);
		else if (m_NumParticles.y > 1) v = glm::vec3(0.0f, 1.0f, 0.0f);
		else if (m_NumParticles.z > 1) v = glm::vec3(0.0f, 0.0f, 1.0f);
		else return glm::vec3(0.0f); // every axis is 1 particle wide — nowhere to separate into
	}

	return glm::normalize(v);
}

glm::vec2 Sim::ScreenToWorld(float mouseX, float mouseY)
{
	// Get current viewport/window size
	float screenWidth = (float)Horizon::Application::Get().GetWindow().GetWidth();
	float screenHeight = (float)Horizon::Application::Get().GetWindow().GetHeight();

	// Normalize to [0,1], flip Y (screen Y grows downward, world Y grows upward)
	float u = mouseX / screenWidth;
	float v = 1.0f - (mouseY / screenHeight);

	return glm::vec2(u * m_DomainDimensions.x, v * m_DomainDimensions.y);
}

glm::vec2 Sim::InteractionForce(const glm::vec2& inputPos, int index)
{
	glm::vec2 force = glm::vec2(0.0f);
	glm::vec2 offset = inputPos - glm::vec2(m_Positions[index].x, m_Positions[index].y);
	float sqrDst = glm::dot(offset, offset);

	float epsilon = FLT_EPSILON;

	if (sqrDst < m_InteractionRadius * m_InteractionRadius)
	{
		float dst = sqrt(sqrDst);
		glm::vec2 dirToInp = dst <= epsilon ? glm::vec2(0.0f) : glm::vec2(offset / dst);

		float centreT = 1.0f - dst / m_InteractionRadius;
		force += glm::vec2((dirToInp.x * m_InteractionStrength - m_Velocities[index].x) * centreT,
			(dirToInp.y * m_InteractionStrength - m_Velocities[index].y) * centreT);
	}

	return force;
}

glm::vec3 Sim::CalculateViscosityForce(int pIndex)
{
	glm::vec3 force = glm::vec3(0.0f);
	glm::vec3 pos = m_Positions[pIndex];

	ForEachPointInRadius(pos, [&](int i)
		{
			if (i == pIndex) return;

			float dist = CalculateDistanceFromParticle(m_PredictedPositions[i], pos);
			float influence = SmoothingKernel(m_SmoothingRadius, dist);
			force += (m_Velocities[i] - m_Velocities[pIndex]) * influence;
		});

	return force * m_ViscosityStrength;
}

void Sim::OnMouseEvent(Horizon::Event& e)
{
	
}

void Sim::RespawnParticles()
{
	m_Positions.clear();
	m_Velocities.clear();
	m_Properties.clear();
	m_Densities.clear();
	m_NearDensities.clear();
	m_CellKeys.clear();
	m_StartIndices.clear();
	m_SpacialLookup.clear();
	m_PredictedPositions.clear();
	m_ReferencePos = m_DomainDimensions * (1.0f / 2.0f);
	m_ParticleCount = m_NumParticles.x * m_NumParticles.y * m_NumParticles.z;
	m_Indices.resize(m_ParticleCount);
	std::iota(m_Indices.begin(), m_Indices.end(), 0);
	SpawnParticles();
}