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

        void renderQuad();

    private:
        bool m_bloom     = true;
        float m_exposure = 1.0f;

        Shader *m_shader           = nullptr;
        Shader *m_shaderLight      = nullptr;
        Shader *m_shaderBlur       = nullptr;
        Shader *m_shaderBloomFinal = nullptr;

        int m_window_width    = 0;
        int m_window_height   = 0;
        unsigned int m_hdrFBO = 0;
        unsigned int m_colorBuffers[2]{0};
        unsigned int m_rboDepth = 0;
        unsigned int m_attachments[2]{0};

        unsigned int m_pingpongFBO[2]{0};
        unsigned int m_pingpongColorbuffers[2]{0};

        unsigned m_quadVAO = 0;
        unsigned m_quadVBO = 0;
    }; // resources
}      // engine

#endif //MATF_RG_PROJECT_BLOOM_HPP
