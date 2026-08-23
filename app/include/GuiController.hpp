//
// Created by ficko on 20. 8. 2026..
//

#ifndef MATF_RG_PROJECT_GUICONTROLLER_HPP
#define MATF_RG_PROJECT_GUICONTROLLER_HPP
#include <engine/core/Controller.hpp>

namespace app {
    class GUIController : public engine::core::Controller {
    public:
        bool lantern_turned_on = false;

        std::string_view name() const override {
            return "app::GUIController";
        }

    private:
        void initialize() override;

        void poll_events() override;

        void draw() override;
    };
} // app

#endif //MATF_RG_PROJECT_GUICONTROLLER_HPP
