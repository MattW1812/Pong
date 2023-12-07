workspace "Pong"
   architecture "x64"
   configurations { "Debug", "Test", "Release" }
   startproject "Pong"

   -- Workspace-wide build options for MSVC
   filter "system:windows"
      buildoptions { "/EHsc", "/Zc:preprocessor", "/Zc:__cplusplus" }

outputDir = "%{cfg.system}-%{cfg.architecture}/%{cfg.buildcfg}"

include "Pong/Build.lua"