//
// Created by ficko on 19. 8. 2026..
//

#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP
#include <engine/core/Controller.hpp>
#include <engine/resources/Bloom.hpp>

namespace app {
class MainController : public engine::core::Controller {
    struct DirLight {
        glm::vec3 direction = glm::vec3(-50.5f, -100.0f, -30.0f);
        glm::vec3 ambient = glm::vec3(0.025f, 0.035f, 0.07f);
        glm::vec3 diffuse = glm::vec3(0.25f, 0.35f, 0.6f);
        glm::vec3 specular = glm::vec3(0.3f, 0.35f, 0.5f);
    };

    struct PointLight {
        bool lantern_turned_on = false;
        glm::vec3 positions[1] = {
                glm::vec3(1.0f, 0.5f, 1.0f)};
        glm::vec3 ambient;
        glm::vec3 diffuse;
        glm::vec3 specular;
        float constant = 1.0f;
        float linear = 0.18f;
        float quadratic = 0.256f;

        enum class State {
            On,
            Off
        };

        void turn(State state) {
            if (state == State::On) {
                ambient = glm::vec3(0.12f, 0.035f, 0.005f);
                diffuse = glm::vec3(5.0f, 1.25f, 0.1f);
                specular = glm::vec3(5.0f, 2.5f, 0.75f);
            } else if (state == State::Off) {
                ambient = glm::vec3(0.0f);
                diffuse = glm::vec3(0.0f);
                specular = glm::vec3(0.0f);
            }
        }
    };

    struct Event {
        float timer = 0.0f;
        bool active = false;
    };

    DirLight m_dir_light;
    PointLight m_point_light;
    Event m_base_event;
    Event m_red_moon_event;
    Event m_sword_event;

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

    DirLight &get_dir_light() {
        return m_dir_light;
    }

    bool &lantern_turned_on() {
        return m_point_light.lantern_turned_on;
    }

    void set_event_flags();
};
}// namespace app

#endif//MATF_RG_PROJECT_MAINCONTROLLER_HPP
