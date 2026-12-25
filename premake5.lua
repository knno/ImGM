local projectName = "ImGM"

newoption {
    trigger = "target-os",
    value = "OS",
    description = "Target operating system",
    allowed = {
        { "windows", "Windows" },
        { "linux",   "Linux" },
        { "macosx",  "macOS" }
    }
}

-- #region Utils

local function sortedMatchDirs(pattern)
    local dirs = os.matchdirs(pattern)
    table.sort(dirs, function(a, b) return tostring(a) < tostring(b) end)
    return dirs
end

function toPascalCase(str)
    local words = string.gsub(str, "[^a-zA-Z0-9]+", " "):gmatch("%S+")
    local pascalCase = ""
    for word in words do
        pascalCase = pascalCase .. word:sub(1, 1):upper() .. word:sub(2):lower()
    end
    return pascalCase
end

function getEnabledExts(configFile)
    local enabled = {}
    local f = io.open(configFile, "r")
    if f then
        for line in f:lines() do
            local ext = line:match("^%s*#define%s+IMEXT_([A-Za-z0-9_]+)")
            if ext then
                enabled[ext:lower()] = true
            end
        end
        f:close()
    end

    local names = {}
    for extName, isEnabled in pairs(enabled) do
        if isEnabled then
            table.insert(names, extName)
        end
    end
    table.sort(names)

    if #names > 0 then
        print("ImGui extensions:")
        for _, extName in ipairs(names) do
            print("  - " .. extName)
        end
    else
        print("ImGui extensions: None")
    end

    return enabled
end

function buildExtIncludeDirs(baseDir, enabledExts)
    local exts = sortedMatchDirs(baseDir .. "/*")
    local incs = {}
    for _, ext in ipairs(exts) do
        local extName = string.match(ext, baseDir .. "/(.+)/?")
        if extName and enabledExts[extName:lower()] then
            print("Adding include dirs for: " .. extName)
            table.insert(incs, ext)
            table.insert(incs, ext .. "/internal")

            if extName == "file_dialog" then
                filter { "action:gmake*", "system:linux" }
                    table.insert(incs, ext .. "/internal/libs/lunasvg/include")
                    table.insert(incs, ext .. "/internal/libs/lunasvg/plutovg/include")
                filter {}
            end
        end
    end
    return incs
end

function buildExtFiles(baseDir, enabledExts)
    local exts = sortedMatchDirs(baseDir .. "/*")
    local filesList = {}
    for _, ext in ipairs(exts) do
        local extName = string.match(ext, baseDir .. "/(.+)/?")
        if extName and enabledExts[extName:lower()] then
            print("Adding files for: " .. extName)
            table.insert(filesList, ext .. "/*.h")
            table.insert(filesList, ext .. "/*.cpp")
            table.insert(filesList, ext .. "/*.inl")
            table.insert(filesList, ext .. "/**/*.h")
            table.insert(filesList, ext .. "/**/*.cpp")
            table.insert(filesList, ext .. "/**/*.inl")

            if extName == "file_dialog" then
                table.insert(filesList, ext .. "/internal/libs/**/*.c")
            end
        end
    end
    return filesList
end

function buildExtExcludes(baseDir, enabledExts)
    local exts = sortedMatchDirs(baseDir .. "/*")
    local filesList = {}
    for _, ext in ipairs(exts) do
        local extName = string.match(ext, baseDir .. "/(.+)/?")
        if extName and enabledExts[extName:lower()] then
            print("Adding excludes for: " .. extName)
            table.insert(filesList, ext .. "/*.local")
            table.insert(filesList, ext .. "/*.local.*")
            table.insert(filesList, ext .. "/**/*.local")
            table.insert(filesList, ext .. "/**/*.local.*")
        end
    end
    return filesList
end

local dllDir = "src/dll/"
local toolsDir = "src/tools/"
local gmProjectDir = "src/gm/" .. projectName .. "/"
local gmProjectExtDir = gmProjectDir .. "extensions/" .. projectName .. "/"
local enabledExts = getEnabledExts(dllDir .. "config.h")
local extIncDirs = buildExtIncludeDirs(dllDir .. "imext", enabledExts)
local extFiles = buildExtFiles(dllDir .. "imext", enabledExts)
local extExcludes = buildExtExcludes(dllDir .. "imext", enabledExts)

local _vpaths = {}

local function applySortedVpaths(vpathMap)
    local keys = {}
    for k, _ in pairs(vpathMap) do
        table.insert(keys, k)
    end
    table.sort(keys)

    for _, k in ipairs(keys) do
        local patterns = vpathMap[k]
        if type(patterns) == "table" then
            table.sort(patterns)
        end
        vpaths({ [k] = patterns })
    end
end

function processImext(baseDir)
    local exts = sortedMatchDirs(baseDir .. "/*")
    for _, ext in ipairs(exts) do
        local extName = string.match(ext, baseDir .. "/(.+)/?")
        if extName and enabledExts[extName:lower()] then
            local pascalCaseExtName = toPascalCase(extName)
            _vpaths[pascalCaseExtName] = {
                ext .. "/*.h",
                ext .. "/*.cpp",
                ext .. "/*.inl",
            }
            _vpaths[pascalCaseExtName .. "/Internal"] = {
                ext .. "/internal/*.h",
                ext .. "/internal/*.cpp",
                ext .. "/internal/*.inl",
            }
            _vpaths[pascalCaseExtName .. "/Wrappers"] = {
                ext .. "/wrappers/**.h",
                ext .. "/wrappers/**.cpp",
                ext .. "/wrappers/**.inl",
            }
        end
    end
end

-- #endregion

workspace "dll"
    configurations { "Debug", "Release" }
    location(dllDir)
    architecture "x86_64"

    if _ACTION == "gmake" or _ACTION == "gmake2" then
        if _OPTIONS["target-os"] == "windows" then
            system "windows"
        elseif _OPTIONS["target-os"] == "linux" then
            system "linux"
        elseif _OPTIONS["target-os"] == "macosx" then
            system "macosx"
        end
    end

project(projectName)
    kind "SharedLib"
    language "C++"
    cppdialect "C++17"
    targetdir(gmProjectExtDir)
    defines {
        "GDKEXTENSION_EXPORTS",
        "__YYDEFINE_EXTENSION_FUNCTIONS__"
    }
    filter { "action:gmake*", "system:linux" }
        defines {
            "PLUTOVG_BUILD_STATIC",
            "LUNASVG_BUILD_STATIC"
        }
    filter {}

    includedirs {
        dllDir,
        dllDir .. "internal",
        dllDir .. "imgui",
        dllDir .. "imgui/internal",
        table.unpack(extIncDirs),
    }

    forceincludes {
        dllDir .. "config.h"
    }

    files {
        dllDir .. "internal/gm.h",
        dllDir .. "*.h",
        dllDir .. "*.cpp",
        dllDir .. "imgui/*.h",
        dllDir .. "imgui/*.cpp",
        dllDir .. "imgui/**/*.h",
        dllDir .. "imgui/**/*.cpp",
        dllDir .. "imgui/**/*.inl",
        dllDir .. "imgui/internal/im*.h",
        dllDir .. "imgui/internal/im*.cpp",
        table.unpack(extFiles),
    }

    filter { "action:gmake*", "system:linux" }
        removefiles {
            "**/svg2png.c",
            "**/svg2png.cpp",
        }
    filter {}
    removefiles {
        "**/svg2png.c",
        "**/svg2png.cpp",
        "**/example/**/*.c",
        "**/example/**/*.cpp"
    }

    excludes {
        dllDir .. ".old.*",
        dllDir .. "**/.old.*",
        dllDir .. "**/*.local",
        dllDir .. "**/*.local.*",
        table.unpack(extExcludes),
    }

    _vpaths = {
        ["Config"] = {
            dllDir .. "config.h",
            dllDir .. "internal/gm.h",
        },
        ["ImGui"] = {
            dllDir .. "imgui/*.h",
            dllDir .. "imgui/*.cpp",
        },
        ["ImGui/Internal"] = {
            dllDir .. "imgui/internal/im*.h",
            dllDir .. "imgui/internal/im*.cpp",
        }
    }

    filter { "action:gmake*", "system:linux" }
        _vpaths = {
            ["Config"] = {
                dllDir .. "config.h",
                dllDir .. "internal/gm.h",
            },
            ["ImGui"] = {
                dllDir .. "imgui/*.h",
                dllDir .. "imgui/*.cpp",
            },
            ["ImGui/Internal"] = {
                dllDir .. "imgui/internal/im*.h",
                dllDir .. "imgui/internal/im*.cpp",
            },
            ["ImGui/Wrappers"] = {
                dllDir .. "imgui/wrappers/**.h",
                dllDir .. "imgui/wrappers/**.cpp",
                dllDir .. "imgui/wrappers/**.inl",
            },
            ["ImExt/Other/LunaSVG"] = {
                dllDir .. "imext/file_dialog/internal/libs/lunasvg/include/**.h",
                dllDir .. "imext/file_dialog/internal/libs/lunasvg/source/**.h",
                dllDir .. "imext/file_dialog/internal/libs/lunasvg/source/**.cpp",
            },
            ["ImExt/Other/PlutoVG"] = {
                dllDir .. "imext/file_dialog/internal/libs/lunasvg/plutovg/include/**.h",
                dllDir .. "imext/file_dialog/internal/libs/lunasvg/plutovg/source/**.h",
                dllDir .. "imext/file_dialog/internal/libs/lunasvg/plutovg/source/**.c",
            }
        }
    filter {}

    processImext(dllDir .. "imext")
    applySortedVpaths(_vpaths)
    objdir("../../temp/$(ShortProjectName)/$(Platform)/$(Configuration)/")

    filter "configurations:Debug"
        defines { "DEBUG" }
        symbols "On"

    filter "configurations:Release"
        defines { "NDEBUG" }
        optimize "On"

    -- Visual Studio action
    filter { "action:vs*" }
        defines { "OS_Windows" }
        toolset "msc"

    -- Windows (gmake / gmake2)
    filter { "action:gmake*", "system:windows" }
        defines { "OS_Windows" }
        toolset "gcc"
        pic "On"
        targetextension ".dll"
        removefiles {
            dllDir .. "imext/file_dialog/internal/libs/lunasvg/**"
        }
        buildoptions { "-Wno-error", "-Wno-trigraphs" }
        links { "ole32", "gdi32", "shell32", "advapi32", "dwmapi", "uuid", "d3dcompiler" }
        linkoptions { "-static" }

    -- Linux (gmake / gmake2)
    filter { "action:gmake*", "system:linux" }
        defines { "OS_Linux" }
        toolset "gcc"
        pic "On"
        targetextension ".so"
        removefiles {
            dllDir .. "imgui/internal/backends/imgui_impl_win32.*",
            dllDir .. "imgui/internal/backends/imgui_impl_dx11.*"
        }
        buildoptions { "-Wno-error", "-Wno-trigraphs", "`pkg-config --cflags gtk+-3.0 gio-2.0`" }
        linkoptions { "`pkg-config --libs gtk+-3.0 gio-2.0`" }

    -- macOS (gmake / gmake2)
    filter { "action:gmake*", "system:macosx" }
        defines { "OS_Mac" }
        toolset "clang"
        pic "On"
        targetextension ".dylib"
        removefiles {
            dllDir .. "imgui/internal/backends/imgui_impl_win32.*",
            dllDir .. "imgui/internal/backends/imgui_impl_dx11.*",
            dllDir .. "imext/file_dialog/internal/libs/lunasvg/**"
        }
        buildoptions { "-ObjC++", "-Wno-error", "-Wno-trigraphs" }
        links { "Cocoa.framework", "Metal.framework", "OpenGL.framework", "IOKit.framework" }
