#include <engine/core/Engine.hpp>
#include <iostream>
#include <MyApp.hpp>

#include "../../engine/libs/glad/include/glad/glad.h"
#include "../../engine/libs/glfw/include/GLFW/glfw3.h"

int main(int argc, char **argv) {
    auto app = std::make_unique<app::MyApp>();

    return app->run(argc, argv);
}
