cmake_minimum_required(VERSION 3.16)
project(Autobus3D LANGUAGES CXX)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 3.3 REQUIRED)

add_executable(Autobus3D
    Source/Main.cpp
    Source/Box.cpp       Header/Box.h
    Source/Bus.cpp       Header/Bus.h
    Source/Cabin.cpp     Header/Cabin.h
    Source/Camera.cpp    Header/Camera.h
    Source/Hud.cpp       Header/Hud.h
    Source/Map.cpp       Header/Map.h
    Source/Model.cpp     Header/Model.h
    Source/Passenger.cpp Header/Passenger.h
    Source/Road.cpp      Header/Road.h
    Source/Route.cpp     Header/Route.h
    Source/Util.cpp      Header/Util.h
    Dependencies/stb_image.h
)

target_compile_features(Autobus3D PRIVATE cxx_std_17)
target_include_directories(Autobus3D PRIVATE Header)
target_include_directories(Autobus3D SYSTEM PRIVATE Dependencies)
target_link_libraries(Autobus3D PRIVATE OpenGL::GL GLEW::GLEW glfw)

find_package(assimp CONFIG QUIET)
if(TARGET assimp::assimp)
    target_link_libraries(Autobus3D PRIVATE assimp::assimp)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64)$")
    foreach(lib libassimp.so.5 libdraco.so.8)
        configure_file(Dependencies/assimp/lib/${lib} lib/${lib} COPYONLY)
    endforeach()
    target_include_directories(Autobus3D SYSTEM PRIVATE Dependencies/assimp/include)
    target_link_libraries(Autobus3D PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/lib/libassimp.so.5")
    set_target_properties(Autobus3D PROPERTIES BUILD_RPATH_USE_ORIGIN TRUE)
    target_link_options(Autobus3D PRIVATE "LINKER:--disable-new-dtags" "LINKER:-rpath-link,${CMAKE_CURRENT_BINARY_DIR}/lib")
else()
    message(FATAL_ERROR "Install Assimp with its CMake configuration (assimp::assimp).")
endif()

configure_file(Shaders/basic.vert Shaders/basic.vert COPYONLY)
configure_file(Shaders/basic.frag Shaders/basic.frag COPYONLY)
configure_file(Resources/student_info.png Resources/student_info.png COPYONLY)
foreach(icon bus digits doors_open doors_closed inspector)
    configure_file(Resources/${icon}.png Resources/${icon}.png COPYONLY)
endforeach()

configure_file(Resources/wheel.obj Resources/wheel.obj COPYONLY)
configure_file(Resources/wheel.mtl Resources/wheel.mtl COPYONLY)
