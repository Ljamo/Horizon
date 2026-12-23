#include "hzpch.h"

#include "BaseMeshes.h"

namespace Horizon
{
	Icosahedron::Icosahedron(float scale)
	{
		float phi = (1.0f + sqrt(5.0f)) * 0.5f; // golden ratio
		float a = 1.0f;
		float b = 1.0f / phi;

		m_Vertices.emplace_back(Vertex({ 0, b * scale, -a * scale }));
		m_Vertices.emplace_back(Vertex({ b * scale, a * scale, 0 }));
		m_Vertices.emplace_back(Vertex({ -b * scale, a * scale, 0 }));
		m_Vertices.emplace_back(Vertex({ 0, b * scale, a * scale }));
		m_Vertices.emplace_back(Vertex({ 0, -b * scale, a * scale }));
		m_Vertices.emplace_back(Vertex({ -a * scale, 0, b * scale }));
		m_Vertices.emplace_back(Vertex({ 0, -b * scale, -a * scale }));
		m_Vertices.emplace_back(Vertex({ a * scale, 0, -b * scale }));
		m_Vertices.emplace_back(Vertex({ a * scale, 0, b * scale }));
		m_Vertices.emplace_back(Vertex({ -a * scale, 0, -b * scale }));
		m_Vertices.emplace_back(Vertex({ b * scale, -a * scale, 0 }));
		m_Vertices.emplace_back(Vertex({ -b * scale, -a * scale, 0 }));

        m_Indices = {
            2, 1, 0,
            1, 2, 3,
            5, 4, 3,
            4, 8, 3,
            7, 6, 0,
            6, 9, 0,
            11, 10, 4,
            10, 11, 6,
            9, 5, 2,
            5, 9, 11,
            8, 7, 1,
            7, 8, 10,
            2, 5, 3,
            8, 1, 3,
            9, 2, 0,
            1, 7, 0,
            11, 9, 6,
            7, 10, 6,
            5, 11, 4,
            10, 8, 4
        };
	}

    UVSphere::UVSphere(int slices, int stacks, float scale)
    {
        constexpr double PI = 3.14159265358979323846;

        // Top vertex
        m_Vertices.emplace_back(Vertex({ 0.0f, scale, 0.0f }));

        // Intermediate rings
        for (int i = 0; i < stacks - 1; i++)
        {
            const double phi = PI * double(i + 1) / double(stacks);

            for (int j = 0; j < slices; j++)
            {
                const double theta = 2.0 * PI * double(j) / double(slices);

                const float x = float(std::sin(phi) * std::cos(theta)) * scale;
                const float y = float(std::cos(phi)) * scale;
                const float z = float(std::sin(phi) * std::sin(theta)) * scale;

                m_Vertices.emplace_back(Vertex({ x, y, z }));
            }
        }

        // Bottom vertex
        m_Vertices.emplace_back(Vertex({ 0.0f, -scale, 0.0f }));

        // ------------------------------------------------------------
        // Top cap
        // ------------------------------------------------------------

        const uint32_t topIndex = 0;

        for (int i = 0; i < slices; i++)
        {
            const uint32_t i0 = uint32_t(i + 1);
            const uint32_t i1 = uint32_t((i + 1) % slices + 1);

            m_Indices.emplace_back(topIndex);
            m_Indices.emplace_back(i1);
            m_Indices.emplace_back(i0);
        }

        // ------------------------------------------------------------
        // Middle
        // ------------------------------------------------------------

        for (int i = 0; i < stacks - 2; i++)
        {
            const uint32_t ring0 = uint32_t(1 + i * slices);
            const uint32_t ring1 = uint32_t(1 + (i + 1) * slices);

            for (int j = 0; j < slices; j++)
            {
                const uint32_t i0 = ring0 + uint32_t(j);
                const uint32_t i1 = ring0 + uint32_t((j + 1) % slices);
                const uint32_t i2 = ring1 + uint32_t(j);
                const uint32_t i3 = ring1 + uint32_t((j + 1) % slices);

                // First triangle
                m_Indices.emplace_back(i0);
                m_Indices.emplace_back(i1);
                m_Indices.emplace_back(i2);

                // Second triangle
                m_Indices.emplace_back(i1);
                m_Indices.emplace_back(i3);
                m_Indices.emplace_back(i2);
            }
        }

        // ------------------------------------------------------------
        // Bottom cap
        // ------------------------------------------------------------

        const uint32_t bottomIndex = uint32_t(m_Vertices.size() - 1);
        const uint32_t bottomRing = bottomIndex - uint32_t(slices);

        for (int i = 0; i < slices; i++)
        {
            const uint32_t i0 = bottomRing + uint32_t(i);
            const uint32_t i1 = bottomRing + uint32_t((i + 1) % slices);

            m_Indices.emplace_back(bottomIndex);
            m_Indices.emplace_back(i0);
            m_Indices.emplace_back(i1);
        }
    }

    Circle::Circle(float cx, float cy, float r, int numSegments)
    {
        constexpr double PI = 3.14159265358979323846;

        // Center vertex
        m_Vertices.emplace_back(Vertex({ cx, cy, 0.0f }));

        // Ring of edge vertices
        for (int i = 0; i < numSegments; i++)
        {
            const double theta = 2.0 * PI * double(i) / double(numSegments);

            const float x = cx + float(std::cos(theta)) * r;
            const float y = cy + float(std::sin(theta)) * r;

            m_Vertices.emplace_back(Vertex({ x, y, 0.0f }));
        }

        // Fan triangles: center + consecutive ring vertices
        const uint32_t centerIndex = 0;

        for (int i = 0; i < numSegments; i++)
        {
            const uint32_t i0 = uint32_t(1 + i);
            const uint32_t i1 = uint32_t(1 + (i + 1) % numSegments);

            m_Indices.emplace_back(centerIndex);
            m_Indices.emplace_back(i0);
            m_Indices.emplace_back(i1);
        }
    }
}
