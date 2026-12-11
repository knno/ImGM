// NOTE: Modified for ImGM

#define IFD_USE_SYSTEM_THEME

#include "ImTheme.h"
#include <imgui.h>
#include "libs/apifilesystem/filesystem.hpp"
#include <clocale>
#if (defined(_WIN32) && defined(IFD_USE_SYSTEM_THEME))
#include <windows.h>
#include <dwmapi.h>
#elif (defined(__APPLE__) && defined(IFD_USE_SYSTEM_THEME))
#include <AppKit/AppKit.h>
#elif (((defined(__linux__) && !defined(__ANDROID__)) || (defined(__FreeBSD__) || defined(__DragonFly__) || defined(__NetBSD__) || defined(__OpenBSD__)) || defined(__sun)) && defined(IFD_USE_SYSTEM_THEME))
#include <gio/gio.h>
#include <gtk/gtk.h>
#endif
#if (defined(_WIN32) && defined(_MSC_VER))
#if defined(IFD_USE_SYSTEM_THEME)
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "advapi32.lib")
#endif
#endif
#if defined(_WIN32)
#if defined(IFD_USE_SYSTEM_THEME)
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#endif
#endif

namespace {

  #if ((defined(_WIN32) || defined(__APPLE__) || (defined(__linux__) && !defined(__ANDROID__)) || (defined(__FreeBSD__) || defined(__DragonFly__) || defined(__NetBSD__) || defined(__OpenBSD__)) || defined(__sun)) && defined(IFD_USE_SYSTEM_THEME))
  typedef struct {
    float red;
    float green;
    float blue;
  } RGBValues;
  #endif

  #if (defined(_WIN32) && defined(IFD_USE_SYSTEM_THEME))
  BOOL isLightTheme() {
    DWORD value = 1;
    DWORD dataSize = sizeof(value);
    LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &dataSize);
    BOOL result = ((status == ERROR_SUCCESS) ? (value == 1) : TRUE);
    return result;
  }

  RGBValues GetWindowColor(ImTheme::ThemeMode theme) {
    RGBValues result = { 0.0, 0.0, 0.0 };
    if (theme == ImTheme::ThemeMode::Light) {
      result.red = (float)(243.0 / 255.0);
      result.green = (float)(243.0 / 255.0);
      result.blue = (float)(243.0 / 255.0);
      return result;
    }
    result.red = (float)(32.0 / 255.0);
    result.green = (float)(32.0 / 255.0);
    result.blue = (float)(32.0 / 255.0);
    return result;
  }

  RGBValues GetTextColor(ImTheme::ThemeMode theme) {
    RGBValues result = { 0.0, 0.0, 0.0 };
    if (theme == ImTheme::ThemeMode::Light) {
      result.red = (float)(0.0 / 255.0);
      result.green = (float)(0.0 / 255.0);
      result.blue = (float)(0.0 / 255.0);
      return result;
    }
    result.red = (float)(255.0 / 255.0);
    result.green = (float)(255.0 / 255.0);
    result.blue = (float)(255.0 / 255.0);
    return result;
  }

  void SwitchToDarkThemeRelativeToCurrentTheme(HWND hWnd) {
    BOOL isDarkTheme = !isLightTheme();
    DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &isDarkTheme, sizeof(isDarkTheme));
  }

  BOOL CALLBACK EnumWindowsProc(HWND hWnd, LPARAM lParam) {
    DWORD hWndProcessId = 0;
    GetWindowThreadProcessId(hWnd, &hWndProcessId);
    if (hWndProcessId == GetCurrentProcessId()) {
      SwitchToDarkThemeRelativeToCurrentTheme(hWnd);
    }
    return TRUE;
  }

  RGBValues GetWindowColor() {
    RGBValues result = { 0.0, 0.0, 0.0 };
    if (isLightTheme()) {
      result.red = (float)(243.0 / 255.0);
      result.green = (float)(243.0 / 255.0);
      result.blue = (float)(243.0 / 255.0);
      return result;
    }
    result.red = (float)(32.0 / 255.0);
    result.green = (float)(32.0 / 255.0);
    result.blue = (float)(32.0 / 255.0);
    return result;
  }

  RGBValues GetTextColor() {
    RGBValues result = { 0.0, 0.0, 0.0 };
    if (isLightTheme()) {
      result.red = (float)(0.0 / 255.0);
      result.green = (float)(0.0 / 255.0);
      result.blue = (float)(0.0 / 255.0);
      return result;
    }
    result.red = (float)(255.0 / 255.0);
    result.green = (float)(255.0 / 255.0);
    result.blue = (float)(255.0 / 255.0);
    return result;
  }

  RGBValues GetAccentColor() {
    DWORD rgbColor = 0;
    BOOL opaque = FALSE;
    RGBValues result = { 0.0, 0.0, 0.0 };
    if (SUCCEEDED(DwmGetColorizationColor(&rgbColor, &opaque))) {
      result.red = (float)(((rgbColor >> 16) & 0xFF) / 255.0);
      result.green = (float)(((rgbColor >> 8) & 0xFF) / 255.0);
      result.blue = (float)((rgbColor & 0xFF) / 255.0);
      return result;
    }
    result.red = (float)(0.0 / 255.0);
    result.green = (float)(120.0 / 255.0);
    result.blue = (float)(215.0 / 255.0);
    return result;
  }
  #elif ((defined(__APPLE__) && defined(__MACH__)) && defined(IFD_USE_SYSTEM_THEME))
  RGBValues GetWindowColor() {
    @autoreleasepool {
      [NSApplication sharedApplication];
      __block RGBValues result = { 0.0, 0.0, 0.0 };
      __block CGFloat red = 0.0, green = 0.0, blue = 0.0, alpha = 1.0;
      [NSApp.effectiveAppearance performAsCurrentDrawingAppearance:^{
        NSColor *windowColor = [NSColor windowBackgroundColor];
        NSColor *rgbColor = [windowColor colorUsingColorSpace:[NSColorSpace sRGBColorSpace]];
        if (rgbColor) {
          [rgbColor getRed:&red green:&green blue:&blue alpha:&alpha];
        }
      }];
      result.red = (float)red;
      result.green = (float)green;
      result.blue = (float)blue;
      return result;
    }
  }

  RGBValues GetTextColor() {
    @autoreleasepool {
      [NSApplication sharedApplication];
      __block RGBValues result = { 0.0, 0.0, 0.0 };
      __block CGFloat red = 0.0, green = 0.0, blue = 0.0, alpha = 1.0;
      [NSApp.effectiveAppearance performAsCurrentDrawingAppearance:^{
        NSColor *textColor = [NSColor labelColor];
        NSColor *rgbColor = [textColor colorUsingColorSpace:[NSColorSpace sRGBColorSpace]];
        if (rgbColor) {
          [rgbColor getRed:&red green:&green blue:&blue alpha:&alpha];
        }
      }];
      result.red = (float)red;
      result.green = (float)green;
      result.blue = (float)blue;
      return result;
    }
  }

  RGBValues GetAccentColor() {
    @autoreleasepool {
      [NSApplication sharedApplication];
      __block RGBValues result = { 0.0, 0.0, 0.0 };
      __block CGFloat red = 0.0, green = 0.0, blue = 0.0, alpha = 1.0;
      [NSApp.effectiveAppearance performAsCurrentDrawingAppearance:^{
        NSColor *accentColor = [NSColor controlAccentColor];
        NSColor *rgbColor = [accentColor colorUsingColorSpace:[NSColorSpace sRGBColorSpace]];
        if (rgbColor) {
          [rgbColor getRed:&red green:&green blue:&blue alpha:&alpha];
        }
      }];
      result.red = (float)red;
      result.green = (float)green;
      result.blue = (float)blue;
      return result;
    }
  }
  #elif (((defined(__linux__) && !defined(__ANDROID__)) || (defined(__FreeBSD__) || defined(__DragonFly__) || defined(__NetBSD__) || defined(__OpenBSD__)) || defined(__sun)) && defined(IFD_USE_SYSTEM_THEME))
  bool gtkinit = false;
  bool isDarkTheme() {
    if (!gtkinit) {
      gtk_init(nullptr, nullptr);
      setlocale(LC_NUMERIC, "C");
    }
    gtkinit = true;
    GtkSettings *settings = gtk_settings_get_default();
    if (!settings) {
      return false;
    }
    gboolean prefer_dark = FALSE;
    gchar *theme_name = nullptr;
    g_object_get(settings, "gtk-application-prefer-dark-theme", &prefer_dark, "gtk-theme-name", &theme_name, nullptr);
    bool is_dark = (prefer_dark == TRUE);
    if (!is_dark && theme_name != nullptr) {
      std::string theme(theme_name);
      if (theme.size() >= 5 && theme.compare(theme.size() - 5, 5, "-dark") == 0) {
        is_dark = true;
      }
    }
    g_free(theme_name);
    return is_dark;
  }

  RGBValues GetWindowColor() {
    bool isLightTheme = !isDarkTheme();
    RGBValues result = { 0.0, 0.0, 0.0 };
    GdkRGBA rgbColor = { 0.0, 0.0, 0.0, 1.0 };
    if (isLightTheme) gdk_rgba_parse(&rgbColor, "#fafafb");
    else gdk_rgba_parse(&rgbColor, "#222226");
    result.red = (float)rgbColor.red;
    result.green = (float)rgbColor.green;
    result.blue = (float)rgbColor.blue;
    return result;
  }

  RGBValues GetTextColor() {
    bool isLightTheme = !isDarkTheme();
    RGBValues result = { 0.0, 0.0, 0.0 };
    GdkRGBA rgbColor = { 0.0, 0.0, 0.0, 1.0 };
    if (isLightTheme) gdk_rgba_parse(&rgbColor, "#000006cc");
    else gdk_rgba_parse(&rgbColor, "#ffffff");
    result.red = (float)rgbColor.red;
    result.green = (float)rgbColor.green;
    result.blue = (float)rgbColor.blue;
    return result;
  }

  RGBValues GetAccentColor() {
    if (!gtkinit) {
      gtk_init(nullptr, nullptr);
      setlocale(LC_NUMERIC, "C");
    }
    gtkinit = true;
    RGBValues result = { 0.0, 0.0, 0.0 };
    GdkRGBA rgbColor = { 0.0, 0.0, 0.0, 1.0 };
    GtkStyleContext *ctx = gtk_style_context_new();
    GtkWidgetPath *path = gtk_widget_path_new();
    gtk_widget_path_append_type(path, GTK_TYPE_WINDOW);
    gtk_style_context_set_path(ctx, path);
    const char *colorNames[] = {
      "accent_bg_color",
      "accent_color",
      "theme_selected_bg_color"
    };
    gboolean exists = FALSE;
    for (size_t i = 0; i < G_N_ELEMENTS(colorNames); i++) {
      if (gtk_style_context_lookup_color(ctx, colorNames[i], &rgbColor)) {
        exists = TRUE;
        break;
      }
    }
    gtk_widget_path_unref(path);
    g_object_unref(ctx);
    if (!exists) {
      gdk_rgba_parse(&rgbColor, "#3584e4");
    }
    result.red = (float)rgbColor.red;
    result.green = (float)rgbColor.green;
    result.blue = (float)rgbColor.blue;
    return result;
  }
  #endif

  struct ImVec3 { float x, y, z; ImVec3(float _x = 0.0f, float _y = 0.0f, float _z = 0.0f) { x = _x; y = _y; z = _z; } };

  void imgui_easy_theming(ImVec3 color_for_text, ImVec3 color_for_head, ImVec3 color_for_area, ImVec3 color_for_body, ImVec3 color_for_pops) {
    ImGuiStyle &style = ImGui::GetStyle();
    style.Colors[ImGuiCol_Text] = ImVec4(color_for_text.x, color_for_text.y, color_for_text.z, 1.00f);
    style.Colors[ImGuiCol_InputTextCursor] = ImVec4(color_for_text.x, color_for_text.y, color_for_text.z, 1.00f);
    style.Colors[ImGuiCol_TextDisabled] = ImVec4(color_for_text.x, color_for_text.y, color_for_text.z, 0.58f);
    style.Colors[ImGuiCol_WindowBg] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 0.95f);
    style.Colors[ImGuiCol_Border] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 0.00f);
    style.Colors[ImGuiCol_BorderShadow] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 0.00f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 1.00f);
    style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 0.75f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 1.00f);
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(color_for_area.x, color_for_area.y, color_for_area.z, 0.47f);
    style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 1.00f);
    style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.21f);
    style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.78f);
    style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 1.00f);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.80f);
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.50f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 1.00f);
    style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 1.0f);
    style.Colors[ImGuiCol_Header] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 0.76f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 0.86f);
    style.Colors[ImGuiCol_HeaderActive] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 1.00f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 1.00f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 0.78f);
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(color_for_body.x, color_for_body.y, color_for_body.z, 1.00f);
    style.Colors[ImGuiCol_Button] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.50f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.86f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 1.00f);
    style.Colors[ImGuiCol_ResizeGrip] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.15f);
    style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.78f);
    style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 1.00f);
    style.Colors[ImGuiCol_PlotLines] = ImVec4(color_for_text.x, color_for_text.y, color_for_text.z, 0.63f);
    style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 1.00f);
    style.Colors[ImGuiCol_PlotHistogram] = ImVec4(color_for_text.x, color_for_text.y, color_for_text.z, 0.63f);
    style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 1.00f);
    style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(color_for_head.x, color_for_head.y, color_for_head.z, 0.43f);
    style.Colors[ImGuiCol_PopupBg] = ImVec4(color_for_pops.x, color_for_pops.y, color_for_pops.z, 0.92f);
  }

  void ApplyEnvironmentTheme() {
    float text_0 = strtof(ngs::fs::environment_get_variable("IMGUI_TEXT_COLOR_0").c_str(), nullptr);
    float text_1 = strtof(ngs::fs::environment_get_variable("IMGUI_TEXT_COLOR_1").c_str(), nullptr);
    float text_2 = strtof(ngs::fs::environment_get_variable("IMGUI_TEXT_COLOR_2").c_str(), nullptr);
    float head_0 = strtof(ngs::fs::environment_get_variable("IMGUI_HEAD_COLOR_0").c_str(), nullptr);
    float head_1 = strtof(ngs::fs::environment_get_variable("IMGUI_HEAD_COLOR_1").c_str(), nullptr);
    float head_2 = strtof(ngs::fs::environment_get_variable("IMGUI_HEAD_COLOR_2").c_str(), nullptr);
    float area_0 = strtof(ngs::fs::environment_get_variable("IMGUI_AREA_COLOR_0").c_str(), nullptr);
    float area_1 = strtof(ngs::fs::environment_get_variable("IMGUI_AREA_COLOR_1").c_str(), nullptr);
    float area_2 = strtof(ngs::fs::environment_get_variable("IMGUI_AREA_COLOR_2").c_str(), nullptr);
    float body_0 = strtof(ngs::fs::environment_get_variable("IMGUI_BODY_COLOR_0").c_str(), nullptr);
    float body_1 = strtof(ngs::fs::environment_get_variable("IMGUI_BODY_COLOR_1").c_str(), nullptr);
    float body_2 = strtof(ngs::fs::environment_get_variable("IMGUI_BODY_COLOR_2").c_str(), nullptr);
    float pops_0 = strtof(ngs::fs::environment_get_variable("IMGUI_POPS_COLOR_0").c_str(), nullptr);
    float pops_1 = strtof(ngs::fs::environment_get_variable("IMGUI_POPS_COLOR_1").c_str(), nullptr);
    float pops_2 = strtof(ngs::fs::environment_get_variable("IMGUI_POPS_COLOR_2").c_str(), nullptr);
    ImVec3 color_for_text(text_0, text_1, text_2);
    ImVec3 color_for_head(head_0, head_1, head_2);
    ImVec3 color_for_area(area_0, area_1, area_2);
    ImVec3 color_for_body(body_0, body_1, body_2);
    ImVec3 color_for_pops(pops_0, pops_1, pops_2);
    imgui_easy_theming(color_for_text, color_for_head, color_for_area, color_for_body, color_for_pops);
  }

} // anonymous namespace

namespace ImTheme {

  ThemeMode DetectWindowsTheme() {
    #if (defined(_WIN32) && defined(IFD_USE_SYSTEM_THEME))
    return isLightTheme() ? ThemeMode::Light : ThemeMode::Dark;
    #else
    return ThemeMode::Light;
    #endif
  }

  void SetupImGuiTheme(ThemeMode theme) {
    #if (defined(_WIN32) && defined(IFD_USE_SYSTEM_THEME))
    RGBValues tc = GetTextColor(theme);
    RGBValues ac = GetAccentColor();
    RGBValues wc = GetWindowColor(theme);
    ngs::fs::environment_set_variable("IMGUI_TEXT_COLOR_0", std::to_string(tc.red));
    ngs::fs::environment_set_variable("IMGUI_TEXT_COLOR_1", std::to_string(tc.green));
    ngs::fs::environment_set_variable("IMGUI_TEXT_COLOR_2", std::to_string(tc.blue));
    ngs::fs::environment_set_variable("IMGUI_HEAD_COLOR_0", std::to_string(ac.red));
    ngs::fs::environment_set_variable("IMGUI_HEAD_COLOR_1", std::to_string(ac.green));
    ngs::fs::environment_set_variable("IMGUI_HEAD_COLOR_2", std::to_string(ac.blue));
    ngs::fs::environment_set_variable("IMGUI_AREA_COLOR_0", std::to_string(ac.red));
    ngs::fs::environment_set_variable("IMGUI_AREA_COLOR_1", std::to_string(ac.green));
    ngs::fs::environment_set_variable("IMGUI_AREA_COLOR_2", std::to_string(ac.blue));
    ngs::fs::environment_set_variable("IMGUI_BODY_COLOR_0", std::to_string(wc.red));
    ngs::fs::environment_set_variable("IMGUI_BODY_COLOR_1", std::to_string(wc.green));
    ngs::fs::environment_set_variable("IMGUI_BODY_COLOR_2", std::to_string(wc.blue));
    ngs::fs::environment_set_variable("IMGUI_POPS_COLOR_0", std::to_string(wc.red));
    ngs::fs::environment_set_variable("IMGUI_POPS_COLOR_1", std::to_string(wc.green));
    ngs::fs::environment_set_variable("IMGUI_POPS_COLOR_2", std::to_string(wc.blue));
    #else
    (void)theme;
    #endif
    ApplyEnvironmentTheme();
  }

  void SetupImGuiTheme() {
    #if (defined(_WIN32) && defined(IFD_USE_SYSTEM_THEME))
    SetupImGuiTheme(DetectWindowsTheme());
    #elif defined(IFD_USE_SYSTEM_THEME)
    RGBValues tc = GetTextColor();
    RGBValues ac = GetAccentColor();
    RGBValues wc = GetWindowColor();
    ngs::fs::environment_set_variable("IMGUI_TEXT_COLOR_0", std::to_string(tc.red));
    ngs::fs::environment_set_variable("IMGUI_TEXT_COLOR_1", std::to_string(tc.green));
    ngs::fs::environment_set_variable("IMGUI_TEXT_COLOR_2", std::to_string(tc.blue));
    ngs::fs::environment_set_variable("IMGUI_HEAD_COLOR_0", std::to_string(ac.red));
    ngs::fs::environment_set_variable("IMGUI_HEAD_COLOR_1", std::to_string(ac.green));
    ngs::fs::environment_set_variable("IMGUI_HEAD_COLOR_2", std::to_string(ac.blue));
    ngs::fs::environment_set_variable("IMGUI_AREA_COLOR_0", std::to_string(ac.red));
    ngs::fs::environment_set_variable("IMGUI_AREA_COLOR_1", std::to_string(ac.green));
    ngs::fs::environment_set_variable("IMGUI_AREA_COLOR_2", std::to_string(ac.blue));
    ngs::fs::environment_set_variable("IMGUI_BODY_COLOR_0", std::to_string(wc.red));
    ngs::fs::environment_set_variable("IMGUI_BODY_COLOR_1", std::to_string(wc.green));
    ngs::fs::environment_set_variable("IMGUI_BODY_COLOR_2", std::to_string(wc.blue));
    ngs::fs::environment_set_variable("IMGUI_POPS_COLOR_0", std::to_string(wc.red));
    ngs::fs::environment_set_variable("IMGUI_POPS_COLOR_1", std::to_string(wc.green));
    ngs::fs::environment_set_variable("IMGUI_POPS_COLOR_2", std::to_string(wc.blue));
    ApplyEnvironmentTheme();
    #else
    ApplyEnvironmentTheme();
    #endif
    float text_0 = strtof(ngs::fs::environment_get_variable("IMGUI_TEXT_COLOR_0").c_str(), nullptr);
    float text_1 = strtof(ngs::fs::environment_get_variable("IMGUI_TEXT_COLOR_1").c_str(), nullptr);
    float text_2 = strtof(ngs::fs::environment_get_variable("IMGUI_TEXT_COLOR_2").c_str(), nullptr);
    float head_0 = strtof(ngs::fs::environment_get_variable("IMGUI_HEAD_COLOR_0").c_str(), nullptr);
    float head_1 = strtof(ngs::fs::environment_get_variable("IMGUI_HEAD_COLOR_1").c_str(), nullptr);
    float head_2 = strtof(ngs::fs::environment_get_variable("IMGUI_HEAD_COLOR_2").c_str(), nullptr);
    float area_0 = strtof(ngs::fs::environment_get_variable("IMGUI_AREA_COLOR_0").c_str(), nullptr);
    float area_1 = strtof(ngs::fs::environment_get_variable("IMGUI_AREA_COLOR_1").c_str(), nullptr);
    float area_2 = strtof(ngs::fs::environment_get_variable("IMGUI_AREA_COLOR_2").c_str(), nullptr);
    float body_0 = strtof(ngs::fs::environment_get_variable("IMGUI_BODY_COLOR_0").c_str(), nullptr);
    float body_1 = strtof(ngs::fs::environment_get_variable("IMGUI_BODY_COLOR_1").c_str(), nullptr);
    float body_2 = strtof(ngs::fs::environment_get_variable("IMGUI_BODY_COLOR_2").c_str(), nullptr);
    float pops_0 = strtof(ngs::fs::environment_get_variable("IMGUI_POPS_COLOR_0").c_str(), nullptr);
    float pops_1 = strtof(ngs::fs::environment_get_variable("IMGUI_POPS_COLOR_1").c_str(), nullptr);
    float pops_2 = strtof(ngs::fs::environment_get_variable("IMGUI_POPS_COLOR_2").c_str(), nullptr);
    static ImVec3 color_for_text = ImVec3(text_0, text_1, text_2);
    static ImVec3 color_for_head = ImVec3(head_0, head_1, head_2);
    static ImVec3 color_for_area = ImVec3(area_0, area_1, area_2);
    static ImVec3 color_for_body = ImVec3(body_0, body_1, body_2);
    static ImVec3 color_for_pops = ImVec3(pops_0, pops_1, pops_2);
    imgui_easy_theming(color_for_text, color_for_head, color_for_area, color_for_body, color_for_pops);
    #if (defined(_WIN32) && defined(IFD_USE_SYSTEM_THEME))
    EnumWindows(EnumWindowsProc, 0);
    #endif
  }

} // namespace ImTheme
