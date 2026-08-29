//
// Created by ficko on 20. 8. 2026..
//

#include <GuiController.hpp>
#include <MainController.hpp>
#include <engine/graphics/GraphicsController.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/resources/ResourcesController.hpp>
#include <engine/resources/Shader.hpp>
#include <engine/util/Configuration.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>

namespace app {
void GUIController::initialize() {
    set_enable(false);
}

void GUIController::poll_events() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    if (platform->key(engine::platform::KeyId::KEY_F2).state() == engine::platform::Key::State::JustPressed) {
        set_enable(!is_enabled());
    }
}

void GUIController::draw() {
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto main_controller = engine::core::Controller::get<MainController>();
    auto camera = graphics->camera();

    graphics->begin_gui();

    ImGui::Begin("GUI:");
    ImGui::Text("Camera position: (%f, %f, %f)", camera->Position.x, camera->Position.y, camera->Position.z);

    ImGui::SeparatorText("Lantern On/Off");
    if (ImGui::Button("On")) {
        main_controller->lantern_turned_on() = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Off")) {
        main_controller->lantern_turned_on() = false;
    }
    if (main_controller->lantern_turned_on()) {
        ImGui::Text("The lantern is turned on!");
    } else {
        ImGui::Text("The lantern is turned off!");
    }

    ImGui::SeparatorText("Directional Light Editor");
    ImGui::InputFloat3("Direction", glm::value_ptr(main_controller->get_dir_light().direction));

    ImGui::Text("Ambient:");
    ImGui::SameLine();
    ImGui::ColorEdit3("Dir Light Ambient", glm::value_ptr(main_controller->get_dir_light().ambient));

    ImGui::Text("Diffuse:");
    ImGui::SameLine();
    ImGui::ColorEdit3("Dir Light Diffuse", glm::value_ptr(main_controller->get_dir_light().diffuse));

    ImGui::Text("Specular:");
    ImGui::SameLine();
    ImGui::ColorEdit3("Dir Light Specular", glm::value_ptr(main_controller->get_dir_light().specular));

    ImGui::SeparatorText("Summon the sword");
    if (ImGui::Button("Start")) {
        main_controller->set_event_flags();
    }

    ImGui::End();

    graphics->end_gui();
}
}// namespace app
