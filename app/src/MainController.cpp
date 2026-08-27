//
// Created by ficko on 19. 8. 2026..
//

#include "../include/MainController.hpp"

#include <GuiController.hpp>
#include <engine/graphics/GraphicsController.hpp>
#include <engine/graphics/OpenGL.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/resources/ResourcesController.hpp>
#include <spdlog/spdlog.h>
#include <engine/resources/Bloom.hpp>

namespace app {
    class MainPlatformEventObserver : public engine::platform::PlatformEventObserver {
    public:
        void on_mouse_move(engine::platform::MousePosition position) override;
    };

    void MainPlatformEventObserver::on_mouse_move(engine::platform::MousePosition position) {
        auto gui_controller = engine::core::Controller::get<GUIController>();
        if (!gui_controller->is_enabled()) {
            auto camera = engine::core::Controller::get<engine::graphics::GraphicsController>()->camera();
            camera->rotate_camera(position.dx, position.dy);
        }
    }

    void MainController::initialize() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        platform->register_platform_event_observer(std::make_unique<MainPlatformEventObserver>());
        engine::graphics::OpenGL::enable_depth_testing();
        m_bloom.init();
    }

    bool MainController::loop() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        if (platform->key(engine::platform::KeyId::KEY_ESCAPE).is_down()) {
            return false;
        }
        if (platform->key(engine::platform::KeyId::KEY_F3).is_down()) {
            summon_sword = true;
        }
        if (platform->key(engine::platform::KeyId::KEY_F4).is_down()) {
            summon_sword   = false;
            red_moon_is_on = false;
            event_is_on    = false;
        }
        if (platform->key(engine::platform::KeyId::KEY_F5).state() == engine::platform::Key::State::JustPressed) {
            bloom_is_on = bloom_is_on ^ true;
        }
        return true;
    }

    void MainController::initiate_event() {
        event_is_on    = true;
        event_timer    = 0.0f;
        red_moon_is_on = false;
        summon_sword   = false;
    }

    void MainController::lighting_init() {
        auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto gui       = engine::core::Controller::get<GUIController>();
        auto graphics  = engine::core::Controller::get<engine::graphics::GraphicsController>();

        engine::resources::Shader *shader = resources->shader("lighting");

        shader->use();
        shader->set_vec3("viewPosition", graphics->camera()->Position);

        auto dir_light_direction     = gui->dir_light_direction;
        glm::vec3 dir_light_ambient  = gui->dir_light_ambient;
        glm::vec3 dir_light_diffuse  = gui->dir_light_diffuse;
        glm::vec3 dir_light_specular = gui->dir_light_specular;

        if (red_moon_is_on) {
            float transition        = glm::clamp((event_timer - red_moon_timer) / 2.0f, 0.0f, 1.0f);
            glm::vec3 begin_diffuse = gui->dir_light_diffuse;
            glm::vec3 end_diffuse   = glm::vec3(0.35f, 0.06f, 0.025f);

            dir_light_diffuse  = glm::mix(begin_diffuse, end_diffuse, transition);
            dir_light_ambient  = glm::vec3(0.025f, 0.035f, 0.07f);
            dir_light_specular = glm::vec3(0.3f, 0.35f, 0.5f);
        } else {
            dir_light_ambient  = gui->dir_light_ambient;
            dir_light_diffuse  = gui->dir_light_diffuse;
            dir_light_specular = gui->dir_light_specular;
        }

        shader->set_vec3("dirLight.direction", dir_light_direction);
        shader->set_vec3("dirLight.ambient", dir_light_ambient);
        shader->set_vec3("dirLight.diffuse", dir_light_diffuse);
        shader->set_vec3("dirLight.specular", dir_light_specular);

        glm::vec3 point_light_positions[] = {
            glm::vec3(1.0f, 0.5f, 1.0f)
        };
        auto point_light_position  = point_light_positions[0];
        auto point_light_constant  = 1.0f;
        auto point_light_linear    = 0.18f;
        auto point_light_quadratic = 0.256f;
        glm::vec3 point_light_diffuse;
        glm::vec3 point_light_ambient;
        glm::vec3 point_light_specular;

        if (gui->lantern_turned_on) {
            point_light_diffuse  = glm::vec3(5.0f, 1.25f, 0.1f);
            point_light_ambient  = glm::vec3(0.12f, 0.035f, 0.005f);
            point_light_specular = glm::vec3(5.0f, 2.5f, 0.75f);
        } else {
            point_light_diffuse  = glm::vec3(0.0f);
            point_light_ambient  = glm::vec3(0.0f);
            point_light_specular = glm::vec3(0.0f);
        }

        shader->set_vec3("pointLights[0].position", point_light_position);
        shader->set_float("pointLights[0].constant", point_light_constant);
        shader->set_float("pointLights[0].linear", point_light_linear);
        shader->set_float("pointLights[0].quadratic", point_light_quadratic);
        shader->set_vec3("pointLights[0].diffuse", point_light_diffuse);
        shader->set_vec3("pointLights[0].ambient", point_light_ambient);
        shader->set_vec3("pointLights[0].specular", point_light_specular);
    }

    void MainController::draw_temple() {
        auto resources                   = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto graphics                    = engine::core::Controller::get<engine::graphics::GraphicsController>();
        engine::resources::Model *temple = resources->model("temple");

        engine::resources::Shader *shader = resources->shader("lighting");

        shader->use();
        shader->set_mat4("projection", graphics->projection_matrix());
        shader->set_mat4("view", graphics->camera()->view_matrix());
        glm::mat4 model = glm::mat4(1.0f);
        model           = glm::translate(model, glm::vec3(0.0f, 0.0f, -0.5f));
        model           = glm::scale(model, glm::vec3(0.1f));
        shader->set_mat4("model", model);
        temple->draw(shader);
    }

    void MainController::draw_samurai() {
        auto resources                    = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto graphics                     = engine::core::Controller::get<engine::graphics::GraphicsController>();
        engine::resources::Model *samurai = resources->model("samurai");

        engine::resources::Shader *shader = resources->shader("lighting");

        shader->use();
        shader->set_mat4("projection", graphics->projection_matrix());
        shader->set_mat4("view", graphics->camera()->view_matrix());
        glm::mat4 model = glm::mat4(1.0f);
        model           = glm::translate(model, glm::vec3(0.0f, 0.0f, 1.0f));
        model           = glm::scale(model, glm::vec3(0.4f));
        shader->set_mat4("model", model);
        samurai->draw(shader);
    }

    void MainController::draw_lantern() {
        auto resources                    = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto graphics                     = engine::core::Controller::get<engine::graphics::GraphicsController>();
        engine::resources::Model *lantern = resources->model("lantern");

        engine::resources::Shader *shader = resources->shader("lighting");

        shader->use();
        shader->set_mat4("projection", graphics->projection_matrix());
        shader->set_mat4("view", graphics->camera()->view_matrix());
        glm::mat4 model = glm::mat4(1.0f);
        model           = glm::translate(model, glm::vec3(1.0f, 0.0f, 1.0f));
        model           = glm::scale(model, glm::vec3(0.2f));
        shader->set_mat4("model", model);
        lantern->draw(shader);
    }

    void MainController::draw_torii() {
        auto resources                  = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto graphics                   = engine::core::Controller::get<engine::graphics::GraphicsController>();
        engine::resources::Model *torii = resources->model("torii");

        engine::resources::Shader *shader = resources->shader("lighting");

        shader->use();
        shader->set_mat4("projection", graphics->projection_matrix());
        shader->set_mat4("view", graphics->camera()->view_matrix());
        glm::mat4 model = glm::mat4(1.0f);
        model           = glm::translate(model, glm::vec3(0.0f, 0.0f, 3.0f));
        model           = glm::scale(model, glm::vec3(0.1f));
        shader->set_mat4("model", model);
        torii->draw(shader);
    }

    void MainController::draw_katana() {
        auto resources                   = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto graphics                    = engine::core::Controller::get<engine::graphics::GraphicsController>();
        engine::resources::Model *katana = resources->model("katana");

        engine::resources::Shader *shader = resources->shader("lighting");

        shader->use();
        shader->set_mat4("projection", graphics->projection_matrix());
        shader->set_mat4("view", graphics->camera()->view_matrix());
        glm::mat4 model = glm::mat4(1.0f);
        model           = glm::translate(model, glm::vec3(0.35f, 0.35f, 1.2f));
        model           = glm::scale(model, glm::vec3(0.05f));
        model           = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        shader->set_mat4("model", model);
        katana->draw(shader);
    }

    void MainController::draw_ground() {
        auto resources                   = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto graphics                    = engine::core::Controller::get<engine::graphics::GraphicsController>();
        engine::resources::Model *ground = resources->model("ground");

        engine::resources::Shader *shader = resources->shader("lighting");

        shader->use();
        shader->set_mat4("projection", graphics->projection_matrix());
        shader->set_mat4("view", graphics->camera()->view_matrix());
        glm::mat4 model = glm::mat4(1.0f);
        model           = glm::translate(model, glm::vec3(0.0f, 0.0f, 1.0f));
        model           = glm::scale(model, glm::vec3(0.1f));
        shader->set_mat4("model", model);
        ground->draw(shader);
    }

    void MainController::update_camera() {
        auto gui_controller = engine::core::Controller::get<GUIController>();
        if (gui_controller->is_enabled()) {
            return;
        }
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
        auto camera   = graphics->camera();
        float dt      = platform->dt();

        if (platform->key(engine::platform::KeyId::KEY_W).is_down()) {
            camera->move_camera(engine::graphics::Camera::Movement::FORWARD, dt);
        }
        if (platform->key(engine::platform::KeyId::KEY_S).is_down()) {
            camera->move_camera(engine::graphics::Camera::Movement::BACKWARD, dt);
        }
        if (platform->key(engine::platform::KeyId::KEY_A).is_down()) {
            camera->move_camera(engine::graphics::Camera::Movement::LEFT, dt);
        }
        if (platform->key(engine::platform::KeyId::KEY_D).is_down()) {
            camera->move_camera(engine::graphics::Camera::Movement::RIGHT, dt);
        }
    }

    void MainController::update() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();

        if (event_is_on) {
            event_timer += platform->dt();
            if (event_timer >= red_moon_timer) {
                red_moon_is_on = true;
            }
            if (event_timer >= sword_timer + red_moon_timer) {
                summon_sword = true;
            }
        }

        update_camera();
    }

    void MainController::begin_draw() {
        engine::graphics::OpenGL::clear_buffers();
    }

    void MainController::draw_skybox() {
        auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto skybox    = resources->skybox("background_skybox");
        auto shader    = resources->shader("skybox");
        auto graphics  = engine::core::Controller::get<engine::graphics::GraphicsController>();
        graphics->draw_skybox(shader, skybox);
    }

    void MainController::draw() {
        lighting_init();
        if (bloom_is_on) {
            m_bloom.begin();
        }
        draw_temple();
        draw_samurai();
        draw_lantern();
        draw_torii();
        if (summon_sword) {
            draw_katana();
        }
        draw_ground();
        draw_skybox();
        if (bloom_is_on) {
            m_bloom.render();
        }
    }

    void MainController::end_draw() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        platform->swap_buffers();
    }
}
