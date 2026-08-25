//
// Created by ficko on 20. 8. 2026..
//

#ifndef MATF_RG_PROJECT_GUICONTROLLER_HPP
#define MATF_RG_PROJECT_GUICONTROLLER_HPP
#include <engine/core/Controller.hpp>
#include <glm/vec3.hpp>

namespace app {
    class GUIController : public engine::core::Controller {
    public:
        bool lantern_turned_on        = false;
        glm::vec3 dir_light_direction = glm::vec3(-50.5f, -100.0f, -30.0f);
        glm::vec3 dir_light_ambient   = glm::vec3(0.025f, 0.035f, 0.07f);
        glm::vec3 dir_light_diffuse   = glm::vec3(0.25f, 0.35f, 0.6f);
        glm::vec3 dir_light_specular  = glm::vec3(0.3f, 0.35f, 0.5f);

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
