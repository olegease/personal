module;
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

export module app.glfw;

import std;

export namespace app::glfw {
    struct Guard {
        Guard( ) {
            // TODO
            glfwInitHint( GLFW_PLATFORM, GLFW_PLATFORM_X11 );
            if ( not glfwInit( )) { throw std::runtime_error{ "app::glfw3: failed to initialize" }; }
        }
        ~Guard( ) {
            glfwTerminate( );
        }
    };

    struct Window {
        using ExtensionList = std::vector< char const * >;
        GLFWwindow *window{ };

        Window( );

        auto required_instance_extensions( ) const -> ExtensionList;

        template <typename Callback, typename ...Args>
        requires std::invocable< Callback &, Args &... >
        void run( Callback &&callback, Args &&...args ) const {
            while ( not glfwWindowShouldClose( window )) {
                glfwPollEvents( );
                std::invoke( callback, args... );
                std::this_thread::sleep_for( std::chrono::milliseconds( 20 ));
            }
        }

    };

    Window::Window( ) {
        glfwWindowHint( GLFW_CLIENT_API, GLFW_NO_API );
        glfwWindowHint( GLFW_RESIZABLE, GLFW_FALSE );
        window = glfwCreateWindow( 800, 600, "Vulkan Tutorial", nullptr, nullptr );
    }

    auto Window::required_instance_extensions( ) const -> ExtensionList {
        using Count = std::uint32_t;
        Count extCount{ };
        auto extNameList = glfwGetRequiredInstanceExtensions( &extCount );

        if ( not extNameList or not extCount ) { throw std::runtime_error{ "app::glfw: failed extension name list" }; }

        return ExtensionList{ std::from_range, std::span{ extNameList, extCount }};
    }
} // namespace `app::glfw`
