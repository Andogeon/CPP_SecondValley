Dear ImGui portable source package
Version: 1.91.9b, docking / multi-viewport branch
License: MIT; see LICENSE.txt.

The upstream files were copied unchanged from the course's Unreal Engine
Engine/ThirdParty/ImGui package. No installer, package manager, network download,
absolute developer path, or separate ImGui DLL is required.

Editor compiles imgui.cpp, imgui_draw.cpp, imgui_tables.cpp, imgui_widgets.cpp,
backends/imgui_impl_win32.cpp and backends/imgui_impl_dx11.cpp directly.
The relative paths are registered in Editor.vcxproj and its filters.
Visual Studio's C++ toolchain and the Windows SDK are build prerequisites.

The Win32 game window still uses the engine's existing GDI renderer.
Direct3D 11 is used only to draw the seven separate native ImGui windows in the
same Editor process. This lesson does not create a game render-texture viewport,
an editor executable in another process, a map editor, or a cooking pipeline.
DX11 libraries are Windows SDK/system dependencies; hardware initialization
falls back to the Windows WARP software device when required.

The tools start hidden. F12 shows/hides them without clearing RAM clip data.
The GDI game backbuffer uses a fixed logical resolution; the resizable Editor
window displays it with a uniform aspect-fit scale and black bars as needed.

Korean UI text uses the Windows-installed Malgun Gothic font when available.
The font is read from the system Windows directory at runtime and is not copied
or redistributed with this source package. Dear ImGui's built-in font is the
fallback. A machine without Malgun Gothic can display the English UI labels.
