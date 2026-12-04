import std;
import vulkan;
import app.glfw;

using std::println;

namespace app {

    constexpr int Exit_Success = 0;
    constexpr int Exit_Failure = 1;

    class App {
        glfw::Guard guardGLFW;
        glfw::Window window;
        vk::raii::Context context;
        vk::raii::Instance instance{ nullptr };
        void init_Vk( );
        void create_Instance( );
        void loop( );
        void clean( );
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
} catch ( std::exception const &e ) {
    println( "std::exception: {}", e.what( ));

    return app::Exit_Failure;
}

namespace app {
    // App public implementation
    void App::run( ) {
        init_Vk( );
        loop( );
    }
    // App private implementation
    void App::loop( ) {
        window.run( []{} );
    }

    void App::create_Instance( ) {
        static constexpr vk::ApplicationInfo infoApp{
            .pApplicationName = "Vulkan Tutorial",
            .apiVersion = vk::ApiVersion14
        };
        auto extRequiredList = window.required_instance_extensions( );
        auto extSupportedList = context.enumerateInstanceExtensionProperties( );

        for ( auto const& extRequired : extRequiredList ) {
            if ( std::ranges::none_of( extSupportedList, [&extRequired]( auto const &extSupported ) {
                return std::string_view{ extRequired } == std::string_view{ extSupported.extensionName };
            })) {
                throw std::runtime_error{ std::format( "app: Required GLFW extension is not supported: {}", extRequired )};
            }
        }

        vk::InstanceCreateInfo infoInstance{
            .pApplicationInfo = &infoApp,
            .enabledExtensionCount = static_cast< std::uint32_t >( extRequiredList.size( )),
            .ppEnabledExtensionNames = extRequiredList.data( ),
        };
        instance = vk::raii::Instance( context, infoInstance );
    }

    void App::init_Vk( ) {
        create_Instance( );
    }

}
