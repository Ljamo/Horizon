#pragma once

#include "Horizon/Renderer/Shader.h"
#include "OpenGLFramebuffer.h"
#include <glm/glm.hpp>

// Remove later
typedef unsigned int GLenum;

namespace Horizon {

	class OpenGLShader : public Shader
	{
	public:
		OpenGLShader(const std::string& filepath);
		OpenGLShader(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc);
		virtual ~OpenGLShader();

		virtual void Bind() const override;
		virtual void Unbind() const override;


		//--------------------------------------------------------------------------------
		virtual void SetMat4(const std::string& name, const glm::mat4& value) override;
		virtual void SetInt(const std::string& name, const int value) override;
		virtual void SetIntArray(const std::string& name, int* values, uint32_t count) override;
		virtual void SetFloat(const std::string& name, const float value) override;
		virtual void SetFloat2(const std::string& name, const glm::vec2& value) override;
		virtual void SetFloat3(const std::string& name, const glm::vec3& value) override;
		virtual void SetFloat4(const std::string& name, const glm::vec4& value) override;
		//------------------------------------------------------------------------------


		virtual const std::string& GetName() const override { return m_Name; }

		void UploadUniformInt(const std::string& name, int value);
		void UploadUniformIntArray(const std::string& name, int* values, uint32_t count);

		void UploadUniformFloat(const std::string& name, float value);
		void UploadUniformFloat2(const std::string& name, const glm::vec2& value);
		void UploadUniformFloat3(const std::string& name, const glm::vec3& value);
		void UploadUniformFloat4(const std::string& name, const glm::vec4& value);

		void UploadUniformMat3(const std::string& name, const glm::mat3& matrix);
		void UploadUniformMat4(const std::string& name, const glm::mat4& matrix);

		void AttachFramebuffer(const Ref<Framebuffer>& framebuffer);

		const bool IsComputeShader() const { return m_IsCompute; }

		void AttachStorageImage(const Ref<Texture2D>& image, uint32_t bindingSlot = 0) override;
		void Dispatch() const override;
	private:
		std::string ReadFile(const std::string& filepath);
		std::unordered_map<GLenum, std::string> PreProcess(const std::string& source);
		void Compile(const std::unordered_map<GLenum, std::string>& shaderSources);
	private:
		uint32_t m_RendererID;
		std::string m_Name;

		Ref<Framebuffer> m_Framebuffer;

		bool m_IsCompute = false;

		// NEW:
		Ref<Texture2D> m_StorageImage;
		uint32_t m_ImageBindingSlot = 0;
	};

}