//
// Created by ficko on 19. 8. 2026..
//

#include "../include/MyApp.hpp"

#include <GuiController.hpp>
#include <MainController.hpp>
#include <spdlog/spdlog.h>

namespace app {
    void MyApp::app_setup() {
        auto main_controller = register_controller<app::MainController>();
        auto gui_controller  = register_controller<app::GUIController>();
        main_controller->after(engine::core::Controller::get<engine::core::EngineControllersEnd>());
        main_controller->before(gui_controller);
    }
} // app
