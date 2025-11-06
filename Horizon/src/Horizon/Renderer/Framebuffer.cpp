#include <hzpch.h>
#include "Framebuffer.h"

#include "Horizon/Renderer/Renderer.h"

#include "Platform/OpenGL/OpenGLFramebuffer.h"

namespace Horizon
{
	Ref<Framebuffer> Framebuffer::Create(const FramebufferSpecification& spec)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None:      HZ_CORE_ASSERT(false, "RendererAPI::None is currently not suppoted!");  return nullptr;
		case RendererAPI::API::OpenGL:    return CreateRef<OpenGLFramebuffer>(spec);
		}

		HZ_CORE_ASSERT(false, "Unknown RendererAPI!");
		return nullptr;
	}
}
