//
// Created by ficko on 19. 8. 2026..
//

#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP
#include <engine/core/Controller.hpp>
#include <engine/resources/Bloom.hpp>

namespace app {
class MainController : public engine::core::Controller {
    bool m_event_is_on = false;
    float m_event_timer = 0.0f;
    bool m_red_moon_is_on = false;
    float m_red_moon_timer = 5.0f;
    bool m_summon_sword = false;
    float m_sword_timer = 5.0f;
    bool m_bloom_is_on = false;
    glm::vec3 m_dir_light_direction = glm::vec3(-50.5f, -100.0f, -30.0f);
    glm::vec3 m_dir_light_ambient = glm::vec3(0.025f, 0.035f, 0.07f);
    glm::vec3 m_dir_light_diffuse = glm::vec3(0.25f, 0.35f, 0.6f);
    glm::vec3 m_dir_light_specular = glm::vec3(0.3f, 0.35f, 0.5f);

    engine::resources::Bloom m_bloom;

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

    glm::vec3 &dir_light_direction() {
        return m_dir_light_direction;
    }

    glm::vec3 &dir_light_ambient() {
        return m_dir_light_ambient;
    }

    glm::vec3 &dir_light_diffuse() {
        return m_dir_light_diffuse;
    }

    glm::vec3 &dir_light_specular() {
        return m_dir_light_specular;
    }

    void set_event_flags();
};
}// namespace app

#endif//MATF_RG_PROJECT_MAINCONTROLLER_HPP
