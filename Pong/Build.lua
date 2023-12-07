project "Pong"
    kind "ConsoleApp"
    cppdialect "C++11"
    targetdir "bin/%{cfg.buildcfg}"
    staticruntime "off"

    files { "src/**.h", "src/**.cpp" }

    includedirs
    {
        "src",
    }

    targetdir ("../bin/" .. outputDir .. "/%{prj.name}")
    objdir ("../bin/int/" .. outputDir .. "/%{prj.name}")

    filter "system:windows"
        systemversion "latest"
        defines { "WINDOWS" }

    filter "configurations:Debug"
        defines { "DEBUG" }
        runtime "Debug"
        symbols "On"

    filter "configurations:Test"
        defines { "TEST" }
        runtime "Release"
        optimize "On"
        symbols "On"

    filter "configurations:Release"
        defines { "RELEASE" }
        runtime "Release"
        optimize "On"
        symbols "Off"