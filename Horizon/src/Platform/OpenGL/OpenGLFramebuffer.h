#pragma once

#include "Horizon/Renderer/Framebuffer.h"

namespace Horizon
{
	class OpenGLFramebuffer : public Framebuffer
	{
	public:
		OpenGLFramebuffer(const FramebufferSpecification& spec);
		virtual ~OpenGLFramebuffer();

		void Invalidate();

		virtual void Bind() override;
		virtual void Unbind() override;

		virtual void Resize(uint32_t width, uint32_t height) override;


		virtual const FramebufferSpecification& GetSpecs() const override { return m_Specs; }
		virtual uint32_t GetColorAttachmenetRendererID() const override { return m_ColorAttachment; }


	private:
		uint32_t m_RendererID = 0;
		uint32_t m_ColorAttachment = 0, m_DepthAttachment = 0;

		FramebufferSpecification m_Specs;
	};
}