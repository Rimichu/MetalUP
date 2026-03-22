find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)

add_executable(MetalUP "MetalUP.cpp")

if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.12")
    set_property(TARGET MetalUP PROPERTY CXX_STANDARD 20)
endif()

target_link_libraries(MetalUP PRIVATE SDL3::SDL3 SDL3_image::SDL3_image)

# Copy runtime DLLs next to the exe after build (CMake >= 3.14 recommended)
if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.14")
    add_custom_command(TARGET MetalUP POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:MetalUP>
            $<TARGET_FILE_DIR:MetalUP>
        COMMAND_EXPAND_LISTS
    )
endif()