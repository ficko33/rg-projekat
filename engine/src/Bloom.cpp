//
// Created by ficko on 25. 8. 2026..
//

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <engine/core/Controller.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/resources/Bloom.hpp>
#include <engine/resources/ResourcesController.hpp>
#include <engine/util/Errors.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace engine::resources {
    void Bloom::init() {
        auto resources = engine::core::Controller::get<ResourcesController>();
        auto platform  = engine::core::Controller::get<platform::PlatformController>();
        auto width     = platform->window()->width();
        auto height    = platform->window()->height();

        m_window_width  = width;
        m_window_height = height;

        m_shader_blur        = resources->shader("blur");
        m_shader_bloom_final = resources->shader("bloom_final");

        create_hdr_framebuffers();
        create_pingpong_framebuffers();

        m_shader_blur->use();
        m_shader_blur->set_int("image", 0);
        m_shader_bloom_final->use();
        m_shader_bloom_final->set_int("scene", 0);
        m_shader_bloom_final->set_int("bloomBlur", 1);
    }

    void Bloom::create_hdr_framebuffers() {
        glGenFramebuffers(1, &m_hdr_fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, m_hdr_fbo);

        glGenTextures(2, m_color_buffers);
        for (unsigned int i = 0; i < 2; i++) {
            glBindTexture(GL_TEXTURE_2D, m_color_buffers[i]);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_window_width, m_window_height, 0, GL_RGBA, GL_FLOAT, NULL);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, m_color_buffers[i], 0);
        }
        glGenRenderbuffers(1, &m_rbo_depth);
        glBindRenderbuffer(GL_RENDERBUFFER, m_rbo_depth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, m_window_width, m_window_height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_rbo_depth);

        m_attachments[0] = GL_COLOR_ATTACHMENT0;
        m_attachments[1] = GL_COLOR_ATTACHMENT1;

        glDrawBuffers(2, m_attachments);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            RG_ENGINE_ERROR(engine::util::EngineError::Type::OpenGLError, "Framebuffer not complete!\n");
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void Bloom::create_pingpong_framebuffers() {
        glGenFramebuffers(2, m_pingpong_fbo);
        glGenTextures(2, m_pingpong_color_buffers);
        for (unsigned int i = 0; i < 2; i++) {
            glBindFramebuffer(GL_FRAMEBUFFER, m_pingpong_fbo[i]);
            glBindTexture(GL_TEXTURE_2D, m_pingpong_color_buffers[i]);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_window_width, m_window_height, 0, GL_RGBA, GL_FLOAT, NULL);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_pingpong_color_buffers[i], 0);
            if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
                RG_ENGINE_ERROR(engine::util::EngineError::Type::OpenGLError, "Framebuffer not complete!");
            }
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Bloom::begin() {
        glBindFramebuffer(GL_FRAMEBUFFER, m_hdr_fbo);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Bloom::render() {
        bool horizontal     = true, first_iteration = true;
        unsigned int amount = 5;
        m_shader_blur->use();
        for (unsigned int i = 0; i < amount; i++) {
            glBindFramebuffer(GL_FRAMEBUFFER, m_pingpong_fbo[horizontal]);
            m_shader_blur->set_int("horizontal", horizontal);

            glActiveTexture(GL_TEXTURE0);

            glBindTexture(GL_TEXTURE_2D, first_iteration
                                             ? m_color_buffers[1]
                                             : m_pingpong_color_buffers[!horizontal]);
            render_quad();
            horizontal = !horizontal;
            if (first_iteration)
                first_iteration = false;
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        m_shader_bloom_final->use();
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, m_color_buffers[0]);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, m_pingpong_color_buffers[!horizontal]);
        m_shader_bloom_final->set_int("bloom", m_bloom);
        m_shader_bloom_final->set_float("exposure", m_exposure);
        render_quad();
    }

    void Bloom::render_quad() {
        if (m_quad_vao == 0) {
            float quadVertices[] = {
                -1.0f,
                1.0f,
                0.0f,
                0.0f,
                1.0f,
                -1.0f,
                -1.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f,
                1.0f,
                0.0f,
                1.0f,
                1.0f,
                1.0f,
                -1.0f,
                0.0f,
                1.0f,
                0.0f,
            };
            glGenVertexArrays(1, &m_quad_vao);
            glGenBuffers(1, &m_quad_vbo);
            glBindVertexArray(m_quad_vao);
            glBindBuffer(GL_ARRAY_BUFFER, m_quad_vbo);
            glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) 0);
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) (3 * sizeof(float)));
        }
        glBindVertexArray(m_quad_vao);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glBindVertexArray(0);
    }
} // namespace engine::resources
