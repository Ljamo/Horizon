#pragma once

#include <glm/glm.hpp>
#include "VertexArray.h"

namespace Horizon {
	
	class RendererAPI
	{
	public:
		enum class API
		{
			None = 0, OpenGL = 1
		};

		enum class Dimension
		{
			_2D = 2, _3D = 3, _ALT = 4
		};

	public:
		virtual void Init() = 0;
		virtual void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
		virtual void SetClearColor(const glm::vec4& color) = 0;
		virtual void Clear() = 0;

		virtual void DrawIndexed(const Ref<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;
		virtual void DrawIndexedInstanced(const Ref<VertexArray>& vertexArray, uint32_t indexCount = 0, uint32_t transformCount = 0) = 0;
		virtual void DrawByGPU(uint32_t numTris) = 0;

		inline static API GetAPI() { return s_API; }
		inline static Dimension GetDimension() { return s_Dimension; }
		static void SetDimension(Dimension d) { s_Dimension = d; }
	private:
		static API s_API;
		static Dimension s_Dimension;
	};

}