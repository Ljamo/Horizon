#include "hzpch.h"
#include "OpenGLFramebuffer.h"
#include "OpenGLTexture.h"

#include <glad/glad.h>

namespace Horizon
{
	OpenGLFramebuffer::OpenGLFramebuffer(const FramebufferSpecification& spec)
		: m_Specs(spec)
	{
		Invalidate();
	}

	OpenGLFramebuffer::~OpenGLFramebuffer()
	{
		glDeleteFramebuffers(1, &m_RendererID); 
		glDeleteTextures(1, &m_ColorAttachment);
		glDeleteTextures(1, &m_DepthAttachment);
	}

	void OpenGLFramebuffer::Invalidate()
	{
		if (m_RendererID)
		{
			glDeleteFramebuffers(1, &m_RendererID);
			glDeleteTextures(1, &m_ColorAttachment);
			glDeleteTextures(1, &m_DepthAttachment);
		}

		glCreateFramebuffers(1, &m_RendererID);
		glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);

		glCreateTextures(GL_TEXTURE_2D, 1, &m_ColorAttachment);
		glBindTexture(GL_TEXTURE_2D, m_ColorAttachment);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Specs.Width, m_Specs.Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ColorAttachment, 0);

		glCreateTextures(GL_TEXTURE_2D, 1, &m_DepthAttachment);
		glBindTexture(GL_TEXTURE_2D, m_DepthAttachment);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH24_STENCIL8, m_Specs.Width, m_Specs.Height, 0, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, NULL);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, m_DepthAttachment, 0);

		HZ_CORE_ASSERT(glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE, "Framebuffer is incomplete!");

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void OpenGLFramebuffer::Bind()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);
		glViewport(0, 0, m_Specs.Width, m_Specs.Height);
	}

	void OpenGLFramebuffer::SetActiveTex(uint32_t offset)
	{
		glActiveTexture(GL_TEXTURE0 + offset);
		glBindTexture(GL_TEXTURE_2D, m_ColorAttachment);
	}

	void OpenGLFramebuffer::Unbind()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void OpenGLFramebuffer::Resize(uint32_t width, uint32_t height)
	{
		m_Specs.Width = width;
		m_Specs.Height = height;
		Invalidate();
	}

	// Target recieves the data from other buffer
	void OpenGLFramebuffer::TransferData(Ref<Framebuffer> target)
	{
		auto openglTarget = std::dynamic_pointer_cast<OpenGLFramebuffer>(target);
		HZ_CORE_ASSERT(openglTarget, "Target framebuffer is not an OpenGLFramebuffer!");

		glBindFramebuffer(GL_READ_FRAMEBUFFER, m_RendererID);

		// Bind target for drawing
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, openglTarget->m_RendererID);

		// Copy the color buffer
		glBlitFramebuffer(
			0, 0, m_Specs.Width, m_Specs.Height,
			0, 0, openglTarget->m_Specs.Width, openglTarget->m_Specs.Height,
			GL_COLOR_BUFFER_BIT,
			GL_NEAREST
		);

		// Unbind
		glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
	}

	void OpenGLFramebuffer::TransferDataToTex(Ref<Texture2D> target)
	{
		auto openglTarget = std::dynamic_pointer_cast<OpenGLTexture2D>(target);
		HZ_CORE_ASSERT(openglTarget, "Target texture is not an OpenGLTexture!");

		glBindFramebuffer(GL_READ_FRAMEBUFFER, m_RendererID);
		glBindTexture(GL_TEXTURE_2D, openglTarget->GetRendererID());

		glCopyTexSubImage2D(
			GL_TEXTURE_2D,
			0,
			0, 0,
			0, 0,
			openglTarget->GetWidth(),
			openglTarget->GetHeight()
		);

		glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	std::vector<float> OpenGLFramebuffer::GetData()
	{
		std::vector<float> pixels;
		pixels.resize(m_Specs.Width * m_Specs.Height * 4);

		glReadBuffer(GL_COLOR_ATTACHMENT0);
		glReadPixels(
			0, 0,
			m_Specs.Width, m_Specs.Height,
			GL_RGBA,
			GL_FLOAT,
			pixels.data()
		);

		return pixels;
	}
}