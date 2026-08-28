//
// Created by ficko on 25. 8. 2026..
//

#ifndef MATF_RG_PROJECT_BLOOM_HPP
#define MATF_RG_PROJECT_BLOOM_HPP
#include <engine/resources/Shader.hpp>

namespace engine::resources {
    class Bloom {
    public:
        void init();

        void create_hdr_framebuffers();

        void create_pingpong_framebuffers();

        void begin();

        void render();

        void render_quad();

    private:
        bool m_bloom     = true;
        float m_exposure = 1.0f;

        Shader *m_shader             = nullptr;
        Shader *m_shader_light       = nullptr;
        Shader *m_shader_blur        = nullptr;
        Shader *m_shader_bloom_final = nullptr;

        int m_window_width     = 0;
        int m_window_height    = 0;
        unsigned int m_hdr_fbo = 0;
        unsigned int m_color_buffers[2]{0};
        unsigned int m_rbo_depth = 0;
        unsigned int m_attachments[2]{0};

        unsigned int m_pingpong_fbo[2]{0};
        unsigned int m_pingpong_color_buffers[2]{0};

        unsigned m_quad_vao = 0;
        unsigned m_quad_vbo = 0;
    }; // resources
}      // engine

#endif //MATF_RG_PROJECT_BLOOM_HPP
