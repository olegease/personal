import std;
import vulkan;

int main( ) {
    std::uint32_t version = vk::enumerateInstanceVersion( );
    std::println( "Vulkan Tutorial\n\tVulkan version: v{}.{}.{}"
        , vk::apiVersionMajor( version )
        , vk::apiVersionMinor( version )
        , vk::apiVersionPatch( version )
    );
}
