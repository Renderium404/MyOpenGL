add_library(MyRender STATIC
    Graphics/GraphicsDevice.h
    Graphics/GraphicsDevice.cpp

    Graphics/ShaderProgram.h
    Graphics/ShaderProgram.cpp

    Renderer/ShaderComposer.h
    Renderer/ShaderComposer.cpp

    Renderer/Renderer.h
    Renderer/Renderer.cpp

    Widget/RenderWidget.h
    Widget/RenderWidget.cpp
)

target_include_directories(MyRender
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(MyRender
    PUBLIC
    Qt5::Widgets
)
