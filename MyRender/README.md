# MyRenderDemo — Qt 5.8 / OpenGL 3.3 Core

Standalone C++11 / Qt 5.8 / desktop OpenGL 3.3 Core sample. No Qt 6 modules or OpenGL ES fallback. QtGui and QtWidgets supply the OpenGL classes used here; the legacy QtOpenGL module is not needed. Choose a Qt 5.8 kit with desktop OpenGL support, matching your compiler and architecture. For Windows/MSVC, example (adjust the path and select the matching generator/toolchain):

```powershell
mkdir build
cd build
cmake .. -DCMAKE_PREFIX_PATH="D:/Qt/Qt5.8.0/5.8/msvc2015_64"
cmake --build . --config Release
.\Release\MyRenderDemo.exe
```

CMake 3.10 or later. With a single-config generator, use `-DCMAKE_BUILD_TYPE=Release` at configure time; the exe is normally directly in build/. Qt runtime DLLs must be available (Qt Creator environment or the matching windeployqt). The Qt kit must support desktop GL, not an ES-only build. The actual context is logged and must be desktop OpenGL >= 3.3 Core; otherwise initialization fails explicitly. The rendering API and GLSL remain at 3.3 / 330 even if the driver supplies a newer Core context.

The build copies Renderer/Shaders to the executable's Shaders directory. Modify those runtime files and click Reload shader files, or rebuild after changing source files. Attach external GLSL permits arbitrary compatible files without recompiling C++.

Module contract: filename Foo.glsl defines `void apply_Foo(inout vec4 color)`; no #version or main. Names must be unique ASCII identifiers starting with a letter. Modules run in attachment order. Only fragment color processing is supported in this demonstration; no general-purpose uniforms, vertex modules, lighting, textures, or render passes. A failed build logs the generated source and shows only the background until the modules are corrected and reloaded. No program cache or automatic file watching.

GL calls and compilation run under the current QOpenGLWidget context. The widget owns its framebuffer and viewport. Cleanup releases resources under the current context and a fresh GraphicsDevice is allocated at initialization. Source reviewed and archive checked; not compiled or GPU-tested against Qt 5.8 in the authoring environment.
