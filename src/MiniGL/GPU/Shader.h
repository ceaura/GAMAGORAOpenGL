//
// Created by Bellaedris on 12/12/2025.
//

#pragma once

#include <map>
#include <glad/glad.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace mgl::gpu
{
/**
 * \brief Creates, compiles and link shader code than will be run on the GPU
 */
class Shader
{
public:
    #pragma region Enum
    /**
     * \brief There are 3 supported programmable shader types: Vertex shaders run on all vertices to transform them,
     * Fragment shades individual framents and compute are independant from the rendering pipeline and allow to do very fast computation,
     * operations on images, and much more.
     * Geometry and Tesselations shaders aren't supported yet.
     */
    enum ShaderType
    {
        Vertex,
        Fragment,
        Compute,
        None
    };
    #pragma endregion Enum

    #pragma region Struct
    /**
     * \brief Describes a shader source code: what type of shader it is and where is the source code located.
     */
    struct ShaderSource
    {
        ShaderType type;
        std::string path;
    };
    #pragma endregion Struct

private:
    #pragma region Members
    uint32_t m_program;
    bool m_created {false};
    bool m_valid {true};
    ShaderType m_type {ShaderType::None};

    std::vector<ShaderSource> m_shaderSources;
    /** \brief we can cache uniform locations to not query them each frame */
    std::map<std::string, int> m_uniformLocationCache;
    #pragma endregion Members

    static GLuint GetShaderType(ShaderType type);
public:
    /**
     * \brief Creates an OpenGL program
     */
    Shader();
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    #pragma region Methods
    /**
     * \brief Add a shader to the shader program. Note that compute shader programs can only contain a single shader.
     * Other programs can contain as many non-compute programs. The usual workflow would be to either add a vertex,
     * then fragment shader, or to add a single compute.
     * \param shaderInfo
     */
    void AddShaderFromFile(const ShaderSource &shaderInfo);

    /**
     * \brief Finalizes the creation of the shader after adding all the individual shaders we wanted.
     */
    void Create();

    /**
     * \brief Recreate the program entirely. Equivalent to creating a new shader and calling the same AddShaderFromFile
     * calls that were used to create the shader.
     */
    void Reload();

    /**
     * \brief Bind the shader for use
     */
    void Bind();

    /**
     * \brief Compute shaders only. Dispatches a compute shader using work groups of size x * y * z.
     * Work group sizes in all dimensions should be a multiple of 32 (Nvidia GPUs have warps of size 32, Amd of size 64).
     * For instance, using a size of 1 * 1 * 1 on an nvidia GPU will result in an entire warp being dispatched, but only 1 thread
     * \param x number of work groups in the X dimension
     * \param y number of work groups in the Y dimension
     * \param z number of work groups in the Z dimension
     */
    void Dispatch(uint32_t x, uint32_t y, uint32_t z);

    /**
     * \brief Wait for a compute shader execution to finish. Does nothing on a non-compute shader
     */
    void Wait();

    #pragma endregion Methods

    #pragma region Uniform data
    GLint GetLocation(const std::string &name) const
    {
        return glGetUniformLocation(m_program, name.c_str());
    }

    void UniformData(const std::string& name, const glm::mat4& mat) const
    {
        glUniformMatrix4fv(GetLocation(name), 1, false, glm::value_ptr(mat));
    }

    void UniformData(const std::string& name, const float x, const float y, const float z, const float w) const
    {
        glUniform4f(GetLocation(name), x, y, z, w);
    }

    void UniformData(const std::string& name, const glm::vec4& data) const
    {
        glUniform4f(GetLocation(name), data.x, data.y, data.z, data.w);
    }

    void UniformData(const std::string& name, const glm::vec3& data) const
    {
        glUniform3f(GetLocation(name), data.x, data.y, data.z);
    }

    void UniformData(const std::string& name, const glm::vec2& data) const
    {
        glUniform2f(GetLocation(name), data.x, data.y);
    }

    void UniformData(const std::string &name, const float x, const float y, const float z) const
    {
        glUniform3f(GetLocation(name), x, y, z);
    }

    void UniformData(const std::string& name, const float x) const
    {
        glUniform1f(GetLocation(name), x);
    }

    void UniformData(const std::string& name, const int x) const
    {
        glUniform1i(GetLocation(name), x);
    }
    #pragma endregion Uniform data
};
} // mgl