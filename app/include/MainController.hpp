//
// Created by ficko on 19. 8. 2026..
//

#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP
#include <engine/core/Controller.hpp>
#include <engine/resources/Bloom.hpp>

namespace app {
    class MainController : public engine::core::Controller {
        bool m_event_is_on     = false;
        float m_event_timer    = 0.0f;
        bool m_red_moon_is_on  = false;
        float m_red_moon_timer = 5.0f;
        bool m_summon_sword    = false;
        float m_sword_timer    = 5.0f;
        bool m_bloom_is_on     = false;

        void initialize() override;

        bool loop() override;

        void lighting_init();

        void draw_temple();

        void draw_samurai();

        void draw_lantern();

        void draw_torii();

        void draw_katana();

        void update_camera();

        void update() override;

        void begin_draw() override;

        void draw_skybox();

        void draw_ground();

        void draw() override;

        void end_draw() override;

    public:
        std::string_view name() const override {
            return "app::MainController";
        }

        void initiate_event();

    private:
        engine::resources::Bloom m_bloom;
    };
}

#endif //MATF_RG_PROJECT_MAINCONTROLLER_HPP
