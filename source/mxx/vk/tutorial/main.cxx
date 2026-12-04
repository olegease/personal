import std;
import vulkan;
import app.glfw;

using std::println;

namespace {
    constexpr int Exit_Success = 0;
    constexpr int Exit_Failure = 1;
}

namespace app {


    class App {
        glfw::Guard guardGLFW;
        glfw::Window window;
        vk::raii::Context context;
        vk::raii::Instance instance{ nullptr };
        void init_Vk( );
        auto create_Instance( ) const -> vk::raii::Instance;
        void loop( ) const;
    public:
        void run( );
    };

}

int main( ) try {
    using namespace app;
    std::uint32_t version = vk::enumerateInstanceVersion( );
    println( "Vulkan Tutorial\n\tVulkan version: v{}.{}.{}"
        , vk::apiVersionMajor( version )
        , vk::apiVersionMinor( version )
        , vk::apiVersionPatch( version )
    );
    App app;
    app.run( );

    return Exit_Success;
} catch ( vk::SystemError const &e ) {
    println( std::cerr, "vk::SystemError: {}", e.what( ));

    return Exit_Failure;
} catch ( std::exception const &e ) {
    println( std::cerr, "std::exception: {}", e.what( ));

    return Exit_Failure;
}

namespace app {
    // App public implementation
    void App::run( ) {
        init_Vk( );
        loop( );
    }
    // App private implementation
    void App::loop( ) const {
        window.run( []{} );
    }

    auto App::create_Instance( ) const -> vk::raii::Instance {
        static constexpr vk::ApplicationInfo infoApp{
            .pApplicationName = "Vulkan Tutorial",
            .apiVersion = vk::ApiVersion14
        };
        auto const extRequireList = window.required_instance_extensions( );
        auto const extSupportList = context.enumerateInstanceExtensionProperties( );

        auto throw_unsupported = []( auto const &requireList, auto const &supportList, auto proj, std::string_view prepend = "" ) {
            auto unsupportedIt = std::ranges::find_if_not( requireList, [&]( auto const &require ) {
                return std::ranges::contains( supportList, std::string_view{ require }, [&]( auto const &support ) {
                    return std::string_view{ std::invoke( proj, support )};
                });
            });

            if ( unsupportedIt != std::ranges::end( requireList )) {
                throw std::runtime_error{ std::format( "app: {} unsupported: {}", prepend, *unsupportedIt )};
            }
        };

        throw_unsupported( extRequireList, extSupportList, &vk::ExtensionProperties::extensionName, "Required GLFW extension" );

        auto const layerRequireList = glfw::Window::ExtensionList{ "VK_LAYER_KHRONOS_validation" };
        auto const layerSupportList = context.enumerateInstanceLayerProperties( );

        throw_unsupported( layerRequireList, layerSupportList, &vk::LayerProperties::layerName, "Requred Vulkan layer" );

        vk::InstanceCreateInfo infoInstance{
            .pApplicationInfo = &infoApp,
            .enabledLayerCount = static_cast< std::uint32_t >( layerRequireList.size( )),
            .ppEnabledLayerNames = layerRequireList.data( ),
            .enabledExtensionCount = static_cast< std::uint32_t >( extRequireList.size( )),
            .ppEnabledExtensionNames = extRequireList.data( ),
        };

        return vk::raii::Instance{ context, infoInstance };
    }

    void App::init_Vk( ) {
        instance = create_Instance( );
    }

}
