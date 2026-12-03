#include "MiniGL/App.h"

class AppSimple : public mgl::App
{
public:
    AppSimple(int width, int height) : App(width, height, 4, 6) {};

protected:
    void Init() override
    {
        // initialize what needs to be rendered here
        // camera
        m_camera = std::make_unique<mgl::Camera>(glm::vec3(0, 0, 0), m_window.AspectRatio(), 70.f, .01f, 1000.f);

        // simple shader
        s.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Vertex, "shaders/default.vert"));
        s.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Fragment, "shaders/default.frag"));
        s.Create();
        s.Bind();

        // meshes to draw
        //m_meshes.push_back(std::move(mgl::Mesh("resources/models/backpack.obj")));
        t = std::make_unique<mgl::gpu::Texture>(mgl::gpu::Texture::TextureTarget::Target2D, "resources/models/diffuse.jpg", true);

    // Render 99000 cubes no opti so big lag 
        // for (int i = 0; i < 33000; i++) {
        //     float posX = static_cast<float>(i);
        //     mgl::Mesh cube = mgl::Mesh::GenerateCube(posX,0,0,1);
        //     m_meshes.push_back(std::move(cube));
        // }
        // for (int i = 0; i < 33000; i++) {
        //     float posY = static_cast<float>(i);
        //     mgl::Mesh cube = mgl::Mesh::GenerateCube(0,posY,0,1);
        //     m_meshes.push_back(std::move(cube));
        // }
        // for (int i = 0; i < 33000; i++) {
        //     float posZ = static_cast<float>(i);
        //     mgl::Mesh cube = mgl::Mesh::GenerateCube(0,0,posZ,1);
        //     m_meshes.push_back(std::move(cube));
        // }

        const int instanceCount = 100;
        std::vector<glm::vec3> translations(instanceCount);
        int index = 0;
        float offset = 0.1f;
        for (int y = -10; y < 10; y += 2)
        {
            for (int x = -10; x < 10; x += 2)
            {
                glm::vec3 translation;
                translation.x = (float)x / 10.0f + offset;
                translation.y = (float)y / 10.0f + offset;
                translation.z = 0;
                translations[index++] = translation;
            }
        }

        mgl::Mesh cube = mgl::Mesh::GenerateCube(0,0,0,0.1);
        m_meshes.push_back(std::move(cube));
        cube.SetupInstanceData(translations, instanceCount);

        /*
        glm::vec3 translations[100];
        int index = 0;
        float offset = 0.1f;
        for(int y = -10; y < 10; y += 2)
        {
            for(int x = -10; x < 10; x += 2)
            {
                glm::vec3 translation;
                translation.x = (float)x / 10.0f + offset;
                translation.y = (float)y / 10.0f + offset;
                translation.z = 0;
                translations[index++] = translation;
            }
        }

        for(unsigned int i = 0; i < 100; i++)
        {
            s.UniformData("offsets[" + std::to_string(i) + "]",translations[i]);
        }
        */

        mgl::gpu::GLUtils::ClearColor({.2f, .2f, .2f, 1.f});
        mgl::gpu::GLUtils::SetDepthTesting(true);
        mgl::gpu::GLUtils::SetViewportSize(m_window.Width(), m_window.Height());
    }

    void Render() override
    {
        m_gpuDeltaTime.Begin();
        // clear the framebuffer
        mgl::gpu::GLUtils::Clear();

        // Render the frame
        mgl::gpu::GLUtils::Clear();

        s.Bind();
        s.UniformData("viewMatrix", m_camera->View());
        s.UniformData("projectionMatrix", m_camera->Projection());
        t->Bind(0);
        for(const auto& mesh : m_meshes)
            mesh.Draw();

        m_gpuDeltaTime.End();
    }

private:
    mgl::gpu::Shader s;
    std::unique_ptr<mgl::gpu::Texture> t;
};


