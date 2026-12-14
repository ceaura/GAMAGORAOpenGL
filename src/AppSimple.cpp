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

        // post process plane
        screen = std::make_unique<mgl::Mesh>(mgl::Mesh::GeneratePlane(1.));

        // Create ping framebuffer
        ping = std::make_unique<mgl::gpu::Framebuffer>(m_window.Width(), m_window.Height());

        mgl::gpu::Texture::TextureDesc pingColorDesc =
        {
            .target = mgl::gpu::Texture::TextureTarget::Target2D,
            .width = m_window.Width(),
            .height = m_window.Height(),
            .format = mgl::gpu::Texture::PixelFormat::RGBA,
            .dataType = mgl::gpu::GLUtils::DataType::Float,
            .minFilter = mgl::gpu::Texture::Filtering::Linear,
            .magFilter = mgl::gpu::Texture::Filtering::Linear,
            .wrapMode = mgl::gpu::Texture::WrapMode::ClampToEdge
        };
        m_pingColorTexture = std::make_shared<mgl::gpu::Texture>(pingColorDesc);

        mgl::gpu::Texture::TextureDesc pingDepthDesc =
        {
            .target = mgl::gpu::Texture::TextureTarget::Target2D,
            .width = m_window.Width(),
            .height = m_window.Height(),
            .format = mgl::gpu::Texture::PixelFormat::DepthComponent,
            .dataType = mgl::gpu::GLUtils::DataType::Float,
            .minFilter = mgl::gpu::Texture::Filtering::Nearest,
            .magFilter = mgl::gpu::Texture::Filtering::Nearest,
            .wrapMode = mgl::gpu::Texture::WrapMode::ClampToBorder
        };
        m_pingDepthTexture = std::make_shared<mgl::gpu::Texture>(pingDepthDesc);

        ping->Attach(mgl::gpu::Framebuffer::Attachment::Color, m_pingColorTexture);
        ping->Attach(mgl::gpu::Framebuffer::Attachment::Depth, m_pingDepthTexture);

        // Create pong framebuffer
        pong = std::make_unique<mgl::gpu::Framebuffer>(m_window.Width(), m_window.Height());

        mgl::gpu::Texture::TextureDesc pongColorDesc =
        {
            .target = mgl::gpu::Texture::TextureTarget::Target2D,
            .width = m_window.Width(),
            .height = m_window.Height(),
            .format = mgl::gpu::Texture::PixelFormat::RGBA,
            .dataType = mgl::gpu::GLUtils::DataType::Float,
            .minFilter = mgl::gpu::Texture::Filtering::Linear,
            .magFilter = mgl::gpu::Texture::Filtering::Linear,
            .wrapMode = mgl::gpu::Texture::WrapMode::ClampToEdge
        };
        m_pongColorTexture = std::make_shared<mgl::gpu::Texture>(pongColorDesc);

        mgl::gpu::Texture::TextureDesc pongDepthDesc =
        {
            .target = mgl::gpu::Texture::TextureTarget::Target2D,
            .width = m_window.Width(),
            .height = m_window.Height(),
            .format = mgl::gpu::Texture::PixelFormat::DepthComponent,
            .dataType = mgl::gpu::GLUtils::DataType::Float,
            .minFilter = mgl::gpu::Texture::Filtering::Nearest,
            .magFilter = mgl::gpu::Texture::Filtering::Nearest,
            .wrapMode = mgl::gpu::Texture::WrapMode::ClampToBorder
        };
        m_pongDepthTexture = std::make_shared<mgl::gpu::Texture>(pongDepthDesc);

        pong->Attach(mgl::gpu::Framebuffer::Attachment::Color, m_pongColorTexture);
        pong->Attach(mgl::gpu::Framebuffer::Attachment::Depth, m_pongDepthTexture);


        // simple shader
        s.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Vertex, "shaders/default.vert"));
        s.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Fragment, "shaders/default.frag"));
        s.Create();

        // post process shader
        postProcess.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Vertex, "shaders/postProcess.vert"));
        postProcess.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Fragment, "shaders/postProcess.frag"));
        postProcess.Create();

        s.Bind();

        // meshes to draw
        //m_meshes.push_back(std::move(mgl::Mesh("resources/models/backpack.obj")));
        t = std::make_unique<mgl::gpu::Texture>(mgl::gpu::Texture::TextureTarget::Target2D, "resources/models/diffuse.jpg", true);

        const int instanceCount = 1000000;
        std::vector<glm::vec3> translations(instanceCount);
        int index = 0;
        float offset = 0.5f;
        for (int y = -10; y < 100; y += 2)
        {
            for (int x = -10; x < 100; x += 2)
            {
                for (int z = -10; z < 100; z += 2) {

                    glm::vec3 translation;
                    translation.x = (float)x / 10.0f + offset;
                    translation.y = (float)y / 10.0f + offset;
                    translation.z = (float)z / 10.0f + offset;
                    translations[index++] = translation;
                }
            }
        }

        mgl::Mesh cube = mgl::Mesh::GenerateCube(0,0,0,0.1);
        cube.SetupInstanceData(translations, instanceCount);
        m_meshes.push_back(std::move(cube));

        mgl::gpu::GLUtils::ClearColor({.2f, .2f, .2f, 1.f});
        mgl::gpu::GLUtils::SetDepthTesting(true);
        mgl::gpu::GLUtils::SetViewportSize(m_window.Width(), m_window.Height());

        // blur shader
        compute.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Compute, "shaders/blur.comp"));
        compute.Create();
    }

    void Render() override
    {
        m_gpuDeltaTime.Begin();

        // Render in the framebuffer
        ping->Bind(mgl::gpu::Framebuffer::Type::ReadWrite);
        // clear the framebuffer
        mgl::gpu::GLUtils::Clear();
        mgl::gpu::GLUtils::SetDepthTesting(true);

        s.Bind();
        s.UniformData("viewMatrix", m_camera->View());
        s.UniformData("projectionMatrix", m_camera->Projection());
        t->Bind(0);
        for (const auto& mesh : m_meshes)
            mesh.DrawInstanced();
        ping->Unbind(mgl::gpu::Framebuffer::Type::ReadWrite);
        mgl::gpu::GLUtils::Clear();

        // blur shader
        compute.Bind();

        int pass;
        for (pass = 0; pass < 6; pass++)
        {
            if (pass % 2 == 0)
            {
                m_pongColorTexture->BindImage(0, 0, mgl::gpu::GLUtils::Access::Write);
                m_pingColorTexture->Bind(1);
            }
            else
            {
                m_pingColorTexture->BindImage(0, 0, mgl::gpu::GLUtils::Access::Write);
                m_pongColorTexture->Bind(1);
            }
            compute.UniformData("framebuffer", 1);
            compute.UniformData("passNmb", pass);
            compute.Dispatch(m_window.Width() / 8, m_window.Height() / 8, 1);
            compute.Wait();
        }
        mgl::gpu::GLUtils::SetViewportSize(m_window.Width(), m_window.Height());

        // On pense que le problème est ici on passe la texture et le framebuffer mais rien en output
        postProcess.Bind();
        postProcess.UniformData("framebuffer", 0);
        if (pass % 2 == 0) m_pingColorTexture->Bind(0);
        else m_pongColorTexture->Bind(0);
        screen->Draw();

        m_gpuDeltaTime.End();
 }
private:
    mgl::gpu::Shader s;
    mgl::gpu::Shader compute;
    mgl::gpu::Shader postProcess;
    std::unique_ptr<mgl::gpu::Texture> t;
    std::shared_ptr<mgl::gpu::Texture> m_pingColorTexture;
    std::shared_ptr<mgl::gpu::Texture> m_pongColorTexture;
    std::shared_ptr<mgl::gpu::Texture> m_pingDepthTexture;
    std::shared_ptr<mgl::gpu::Texture> m_pongDepthTexture;
    std::unique_ptr<mgl::gpu::Framebuffer> ping;
    std::unique_ptr<mgl::gpu::Framebuffer> pong;
    std::unique_ptr<mgl::Mesh> screen{};
};


