//
// Created by ficko on 19. 8. 2026..
//

#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP
#include <engine/core/Controller.hpp>

namespace app {
    class MainController : public engine::core::Controller {
        void initialize() override;

        bool loop() override;

        void lighting_init();

        void draw_temple();

        void draw_samurai();

        void draw_lantern();

        void draw_torii();

        void update_camera();

        void update() override;

        void begin_draw() override;

        void draw_skybox();

        void draw() override;

        void end_draw() override;

    public:
        std::string_view name() const override {
            return "app::MainController";
        }
    };
}

#endif //MATF_RG_PROJECT_MAINCONTROLLER_HPP
