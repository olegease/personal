module;
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

export module app.glfw;

import std;

export namespace app::glfw {
    struct Guard {
        Guard( ) {
            if ( not glfwInit( )) { throw std::runtime_error{ "app::glfw3: failed to initialize" }; }
        }
        ~Guard( ) {
            glfwTerminate( );
        }
    };

    struct Window {
        GLFWwindow *window{ };

        Window( );

        auto required_instance_extensions( ) const -> std::vector< char const * >;

        template <typename Callback, typename ...Args>
        requires std::invocable< Callback &, Args &... >
        void run( Callback &&callback, Args &&...args ) {
            while (not glfwWindowShouldClose( window )) {
                glfwPollEvents( );
                std::invoke( callback, args... );
            }
        }

    };

    Window::Window( ) {
        glfwWindowHint( GLFW_CLIENT_API, GLFW_NO_API );
        glfwWindowHint( GLFW_RESIZABLE, GLFW_FALSE );
        window = glfwCreateWindow( 800, 600, "Vulkan Tutorial", nullptr, nullptr );
    }

    auto Window::required_instance_extensions( ) const -> std::vector< char const * > {
        using Count = std::uint32_t;
        Count extCount{ };
        auto extNames = glfwGetRequiredInstanceExtensions( &extCount );

        if ( not extCount ) { throw std::runtime_error{ "app::glfw: zero extension name list" }; }

        std::vector< char const * > extVector;
        extVector.reserve( extCount );

        for ( Count i = 0; i < extCount; ++i ) {
            extVector.push_back( extNames[i] );
        }

        return extVector;
    }
} // namespace `app::glfw`
