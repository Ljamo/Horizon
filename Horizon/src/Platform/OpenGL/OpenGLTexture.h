#pragma once

#include "Horizon/Renderer/Texture.h"

#include <glad/glad.h>

namespace Horizon {

	class OpenGLTexture2D : public Texture2D
	{
	public:
		OpenGLTexture2D(uint32_t width, uint32_t height, bool isFloatTex);
		OpenGLTexture2D(const std::string& path);
		OpenGLTexture2D(unsigned char* data, uint32_t size);
		virtual ~OpenGLTexture2D();

		virtual uint32_t GetWidth() const override { return m_Width; }
		virtual uint32_t GetHeight() const override { return m_Height; }
		virtual std::string GetPath() const override { return m_Path; }

		virtual void Resize(uint32_t width, uint32_t height);

		virtual void SetData(void* data, uint32_t size) override;

		virtual void Bind(uint32_t slot = 0) const override;

		virtual bool operator==(const Texture& other) const override
		{
			return m_RendererID == ((OpenGLTexture2D&)other).m_RendererID;
		}

		const uint32_t GetRendererID() const { return m_RendererID; }

		virtual bool HasPath() const override { return m_HasPath; }

	private:
		std::string m_Path;
		uint32_t m_Width, m_Height;
		uint32_t m_RendererID;
		GLenum m_InternalFormat, m_DataFormat;

		uint32_t m_Type;

		bool m_HasPath = true;
	};

}