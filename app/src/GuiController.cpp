//
// Created by ficko on 20. 8. 2026..
//

#include "../include/GuiController.hpp"

#include <imgui.h>
#include <MainController.hpp>
#include <engine/graphics/GraphicsController.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/resources/ResourcesController.hpp>
#include <engine/resources/Shader.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "../../engine/test/app/include/app/MainController.hpp"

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
        auto graphics  = engine::core::Controller::get<engine::graphics::GraphicsController>();
        auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto camera    = graphics->camera();

        graphics->begin_gui();

        ImGui::Begin("GUI:");
        ImGui::Text("Camera position: (%f, %f, %f)", camera->Position.x, camera->Position.y, camera->Position.z);

        ImGui::SeparatorText("Lantern On/Off");
        if (ImGui::Button("On")) {
            lantern_turned_on = true;
        }
        ImGui::SameLine();
        if (ImGui::Button("Off")) {
            lantern_turned_on = false;
        }
        if (lantern_turned_on) {
            ImGui::Text("The lantern is turned on!");
        } else {
            ImGui::Text("The lantern is turned off!");
        }

        ImGui::SeparatorText("Directional Light Editor");
        ImGui::InputFloat3("Direction", glm::value_ptr(dir_light_direction));

        ImGui::Text("Ambient:");
        ImGui::SameLine();
        ImGui::ColorEdit3("Dir Light Ambient", (float *) &dir_light_ambient);

        ImGui::Text("Diffuse:");
        ImGui::SameLine();
        ImGui::ColorEdit3("Dir Light Diffuse", (float *) &dir_light_diffuse);

        ImGui::Text("Specular:");
        ImGui::SameLine();
        ImGui::ColorEdit3("Dir Light Specular", (float *) &dir_light_specular);

        ImGui::SeparatorText("Summon the sword");
        if (ImGui::Button("Initiate")) {
            auto main_controller = engine::core::Controller::get<MainController>();

            main_controller->initiate_event();
        }

        ImGui::End();

        graphics->end_gui();
    }
} // app
