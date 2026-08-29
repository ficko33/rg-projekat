//
// Created by ficko on 19. 8. 2026..
//

#include <GuiController.hpp>
#include <MainController.hpp>
#include <engine/graphics/GraphicsController.hpp>
#include <engine/graphics/OpenGL.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/resources/Bloom.hpp>
#include <engine/resources/ResourcesController.hpp>
#include <spdlog/spdlog.h>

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
        m_sword_event.active = true;
    }
    if (platform->key(engine::platform::KeyId::KEY_F4).is_down()) {
        m_sword_event.active = false;
        m_red_moon_event.active = false;
        m_base_event.active = false;
    }
    if (platform->key(engine::platform::KeyId::KEY_F5).state() == engine::platform::Key::State::JustPressed) {
        m_bloom.is_active() = m_bloom.is_active() ^ true;
    }
    return true;
}

void MainController::set_event_flags() {
    m_base_event.active = true;
    m_base_event.timer = 0.0f;
    m_red_moon_event.active = false;
    m_red_moon_event.timer = 5.0f;
    m_sword_event.active = false;
    m_sword_event.timer = 5.0f;
}

void MainController::lighting_init() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();

    engine::resources::Shader *shader = resources->shader("lighting");

    shader->use();

    auto dir_light_direction = m_dir_light.direction;
    glm::vec3 dir_light_ambient = m_dir_light.ambient;
    glm::vec3 dir_light_diffuse = m_dir_light.diffuse;
    glm::vec3 dir_light_specular = m_dir_light.specular;

    if (m_red_moon_event.active) {
        float transition = glm::clamp((m_base_event.timer - m_red_moon_event.timer) / 2.0f, 0.0f, 1.0f);
        glm::vec3 begin_diffuse = m_dir_light.diffuse;

        glm::vec3 end_diffuse = glm::vec3(0.35f, 0.06f, 0.025f);

        dir_light_diffuse = glm::mix(begin_diffuse, end_diffuse, transition);
        dir_light_ambient = glm::vec3(0.025f, 0.035f, 0.07f);
        dir_light_specular = glm::vec3(0.3f, 0.35f, 0.5f);
    } else {
        dir_light_ambient = m_dir_light.ambient;
        dir_light_diffuse = m_dir_light.diffuse;
        dir_light_specular = m_dir_light.specular;
    }

    shader->set_vec3("dirLight.direction", dir_light_direction);
    shader->set_vec3("dirLight.ambient", dir_light_ambient);
    shader->set_vec3("dirLight.diffuse", dir_light_diffuse);
    shader->set_vec3("dirLight.specular", dir_light_specular);

    if (m_point_light.lantern_turned_on) {
        m_point_light.turn(PointLight::State::On);
    } else {
        m_point_light.turn(PointLight::State::Off);
    }

    shader->set_vec3("pointLights[0].position", m_point_light.positions[0]);
    shader->set_float("pointLights[0].constant", m_point_light.constant);
    shader->set_float("pointLights[0].linear", m_point_light.linear);
    shader->set_float("pointLights[0].quadratic", m_point_light.quadratic);
    shader->set_vec3("pointLights[0].diffuse", m_point_light.diffuse);
    shader->set_vec3("pointLights[0].ambient", m_point_light.ambient);
    shader->set_vec3("pointLights[0].specular", m_point_light.specular);
}

void MainController::draw_temple() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *temple = resources->model("temple");

    engine::resources::Shader *shader = resources->shader("lighting");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, -0.5f));
    model = glm::scale(model, glm::vec3(0.1f));
    shader->set_mat4("model", model);
    temple->draw(shader);
}

void MainController::draw_samurai() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *samurai = resources->model("samurai");

    engine::resources::Shader *shader = resources->shader("lighting");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    samurai->draw(shader);
}

void MainController::draw_lantern() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *lantern = resources->model("lantern");

    engine::resources::Shader *shader = resources->shader("lighting");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(1.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(0.2f));
    shader->set_mat4("model", model);
    lantern->draw(shader);
}

void MainController::draw_torii() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *torii = resources->model("torii");

    engine::resources::Shader *shader = resources->shader("lighting");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, 3.0f));
    model = glm::scale(model, glm::vec3(0.1f));
    shader->set_mat4("model", model);
    torii->draw(shader);
}

void MainController::draw_katana() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *katana = resources->model("katana");

    engine::resources::Shader *shader = resources->shader("lighting");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.35f, 0.35f, 1.2f));
    model = glm::scale(model, glm::vec3(0.05f));
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    shader->set_mat4("model", model);
    katana->draw(shader);
}

void MainController::draw_ground() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *ground = resources->model("ground");

    engine::resources::Shader *shader = resources->shader("lighting");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(0.1f));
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
    auto camera = graphics->camera();
    float dt = platform->dt();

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

    if (m_base_event.active) {
        m_base_event.timer += platform->dt();
        if (m_base_event.timer >= m_red_moon_event.timer) {
            m_red_moon_event.active = true;
        }
        if (m_base_event.timer >= m_sword_event.timer + m_red_moon_event.timer) {
            m_sword_event.active = true;
        }
    }

    update_camera();
}

void MainController::begin_draw() {
    engine::graphics::OpenGL::clear_buffers();
}

void MainController::draw_skybox() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto skybox = resources->skybox("background_skybox");
    auto shader = resources->shader("skybox");
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    graphics->draw_skybox(shader, skybox);
}

void MainController::draw() {
    lighting_init();
    if (m_bloom.is_active()) {
        m_bloom.begin();
    }
    draw_temple();
    draw_samurai();
    draw_lantern();
    draw_torii();
    if (m_sword_event.active) {
        draw_katana();
    }
    draw_ground();
    draw_skybox();
    if (m_bloom.is_active()) {
        m_bloom.render();
    }
}

void MainController::end_draw() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    platform->swap_buffers();
}
}// namespace app
