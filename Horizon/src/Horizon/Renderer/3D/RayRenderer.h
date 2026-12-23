#pragma once

#include "..\PerspectiveCamera.h"
#include "hzpch.h"
#include <glm/glm.hpp>
#include <vector>
#include <map>
#include <array>
#include <string>
#include <memory>

#include "Horizon/Renderer/Buffer.h"
#include "Horizon/Renderer/Framebuffer.h"
#include "Horizon/Renderer/Texture.h"

// #include "../Model/Model.h"

namespace Horizon
{
	class RayRenderer
	{
	public:
		static void Init();
		static void Shutdown();

		static void BeginScene(const PerspectiveCamera& camera, glm::vec2 dimensions, float time);
		static void EndScene();
		static void DrawScreenQuad();

		static void BindAccum(Ref<Framebuffer> crntBuffer, Ref<Texture2D> prevImage, uint32_t crnt, uint32_t prev);
		static void BindAccum(Ref<Framebuffer> crntBuffer, Ref<Framebuffer> prevBuffer, uint32_t crnt, uint32_t prev);

		// static void DrawCube((const Ref<Horizon::Model>& model, const glm::vec3& position, const glm::vec3& size);
		static void BindAccumTexture(Ref<Texture2D> screenTex, uint32_t slot = 0);

	private:
	};
}