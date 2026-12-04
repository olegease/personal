cmake_minimum_required( VERSION 4.5 )
project( vk_tutorial VERSION 0.0.0 LANGUAGES CXX )

set( APP ${PROJECT_NAME} )

set( CMAKE_CXX_STANDARD 23 )
set( CMAKE_CXX_STANDARD_REQUIRED ON )
set( CMAKE_CXX_EXTENSIONS OFF )

find_package( Vulkan REQUIRED )

set( APP_MODULE_VULKAN ${APP}_vulkan )
add_library( ${APP_MODULE_VULKAN} )
target_sources( ${APP_MODULE_VULKAN}
PUBLIC
    FILE_SET CXX_MODULES
    BASE_DIRS "${Vulkan_INCLUDE_DIR}"
    FILES "${Vulkan_INCLUDE_DIR}/vulkan/vulkan.cppm"
)
target_compile_definitions( ${APP_MODULE_VULKAN}
PUBLIC
    VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
    VK_USE_PLATFORM_XLIB_KHR
)
target_link_libraries( ${APP_MODULE_VULKAN}
PUBLIC
    Vulkan::Vulkan
)
add_library( app::vulkan ALIAS ${APP_MODULE_VULKAN} )

find_package( glfw3 REQUIRED )

set( APP_MODULE_GLFW ${APP}_glfw )
add_library( ${APP_MODULE_GLFW} )
target_sources( ${APP_MODULE_GLFW}
PUBLIC
    FILE_SET CXX_MODULES
    BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}"
    FILES glfw.ixx
#PRIVATE ${APP_IMPL_FILES}
)
target_link_libraries( ${APP_MODULE_GLFW}
PRIVATE
    glfw
)
add_library( app::glfw ALIAS ${APP_MODULE_GLFW} )

add_executable( ${APP} main.cxx )
target_link_libraries( ${APP}
PRIVATE
    app::vulkan
    app::glfw
)
