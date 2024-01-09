project "Pong"
    kind "ConsoleApp"
    cppdialect "C++11"
    targetdir "bin/%{cfg.buildcfg}"
    staticruntime "off"

    files { "src/**.h", "src/**.cpp" }

    includedirs
    {
        "src",
        "vendor/glew/include",
        "vendor/glm",
        "vendor/stb_image",
    }

    defines { "GLEW_STATIC" }

    libdirs
    {
        "vendor/glew/lib/Release/x64",
    }

    links
    {
        "opengl32.lib",
        "glew32s.lib",
    }

    targetdir ("../bin/" .. outputDir .. "/%{prj.name}")
    objdir ("../bin/int/" .. outputDir .. "/%{prj.name}")

    filter "system:windows"
        systemversion "latest"
        defines 
        {
            "WINDOWS",
            "WIN32_LEAN_AND_MEAN"
        }

    filter "configurations:Debug"
        defines { "DEBUG" }
        runtime "Debug"
        symbols "On"

    filter "configurations:Development"
        defines { "DEVELOPMENT" }
        runtime "Release"
        optimize "On"
        symbols "On"

    filter "configurations:Release"
        defines { "RELEASE" }
        runtime "Release"
        optimize "On"
        symbols "Off"