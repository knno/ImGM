// NOTE: Modified for ImGM

#include "ImTheme.h"
#include <imgui.h>
#include "libs/apifilesystem/filesystem.hpp"
#include <clocale>
#if defined(_WIN32)
#include <windows.h>
#include <dwmapi.h>
#elif (defined(__APPLE__) && defined(__MACH__))
#include <AppKit/AppKit.h>
#elif (defined(__linux__) && !defined(__ANDROID__))
#include <gio/gio.h>
#include <gtk/gtk.h>
#endif
#if (defined(_WIN32) && defined(_MSC_VER))
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "advapi32.lib")
#endif
#if defined(_WIN32)
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#endif

namespace {

  typedef struct {
    float red;
    float green;
    float blue;
  } RGBValues;

  #if defined(_WIN32)
  BOOL isLightTheme() {
    DWORD value = 1;
    DWORD dataSize = sizeof(value);
    LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &dataSize);
    BOOL result = ((status == ERROR_SUCCESS) ? (value == 1) : TRUE);
    return result;
  }

  void SwitchThemeRelativeToMode(HWND hWnd, ImTheme::ThemeMode theme) {
    BOOL isDarkTheme = (theme == ImTheme::ThemeMode::Dark);
    DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &isDarkTheme, sizeof(isDarkTheme));
  }

  ImTheme::ThemeMode imTheme = ImTheme::ThemeMode::Light;
  BOOL CALLBACK EnumWindowsProc(HWND hWnd, LPARAM lParam) {
    DWORD hWndProcessId = 0;
    GetWindowThreadProcessId(hWnd, &hWndProcessId);
    if (hWndProcessId == GetCurrentProcessId()) {
      SwitchThemeRelativeToMode(HWND hWnd, imTheme);
    }
    return TRUE;
  }

  RGBValues GetWindowColorForMode(ImTheme::ThemeMode theme) {
    RGBValues result = { 0.0f, 0.0f, 0.0f };
    if (theme == ImTheme::ThemeMode::Light) {
      result.red = (float)(243.0f / 255.0f);
      result.green = (float)(243.0f / 255.0f);
      result.blue = (float)(243.0f / 255.0f);
      imTheme = ImTheme::ThemeMode::Light;
      EnumWindows(EnumWindowsProc, 0);
      return result;
    }
    result.red = (float)(32.0f / 255.0f);
    result.green = (float)(32.0f / 255.0f);
    result.blue = (float)(32.0f / 255.0f);
    imTheme = ImTheme::ThemeMode::Dark;
    EnumWindows(EnumWindowsProc, 0);
    return result;
  }

  RGBValues GetTextColorForMode(ImTheme::ThemeMode theme) {
    RGBValues result = { 0.0f, 0.0f, 0.0f };
    if (theme == ImTheme::ThemeMode::Light) {
      result.red = (float)(0.0f / 255.0f);
      result.green = (float)(0.0f / 255.0f);
      result.blue = (float)(0.0f / 255.0f);
      imTheme = ImTheme::ThemeMode::Light;
      EnumWindows(EnumWindowsProc, 0);
      return result;
    }
    result.red = (float)(255.0f / 255.0f);
    result.green = (float)(255.0f / 255.0f);
    result.blue = (float)(255.0f / 255.0f);
    imTheme = ImTheme::ThemeMode::Dark;
    EnumWindows(EnumWindowsProc, 0);
    return result;
  }

  RGBValues GetWindowColor() {
    RGBValues result = { 0.0f, 0.0f, 0.0f };
    if (isLightTheme()) {
      result.red = (float)(243.0f / 255.0f);
      result.green = (float)(243.0f / 255.0f);
      result.blue = (float)(243.0f / 255.0f);
      imTheme = isLightTheme();
      EnumWindows(EnumWindowsProc, 0);
      return result;
    }
    result.red = (float)(32.0f / 255.0f);
    result.green = (float)(32.0f / 255.0f);
    result.blue = (float)(32.0f / 255.0f);
    imTheme = isLightTheme();
    EnumWindows(EnumWindowsProc, 0);
    return result;
  }

  RGBValues GetTextColor() {
    RGBValues result = { 0.0f, 0.0f, 0.0f };
    if (isLightTheme()) {
      result.red = (float)(0.0f / 255.0f);
      result.green = (float)(0.0f / 255.0f);
      result.blue = (float)(0.0f / 255.0f);
      imTheme = isLightTheme();
      EnumWindows(EnumWindowsProc, 0);
      return result;
    }
    result.red = (float)(255.0f / 255.0f);
    result.green = (float)(255.0f / 255.0f);
    result.blue = (float)(255.0f / 255.0f);
    imTheme = isLightTheme();
    EnumWindows(EnumWindowsProc, 0);
    return result;
  }

  RGBValues GetAccentColor() {
    DWORD rgbColor = 0;
    BOOL opaque = FALSE;
    RGBValues result = { 0.0f, 0.0f, 0.0f };
    if (SUCCEEDED(DwmGetColorizationColor(&rgbColor, &opaque))) {
      result.red = (float)(((rgbColor >> 16) & 0xFF) / 255.0f);
      result.green = (float)(((rgbColor >> 8) & 0xFF) / 255.0f);
      result.blue = (float)((rgbColor & 0xFF) / 255.0f);
      return result;
    }
    result.red = (float)(0.0f / 255.0f);
    result.green = (float)(120.0f / 255.0f);
    result.blue = (float)(215.0f / 255.0f);
    return result;
  }
  #elif (defined(__APPLE__) && defined(__MACH__))
  BOOL isDarkTheme() {
    [NSApplication sharedApplication];
    NSAppearance *appearance = [NSApp effectiveAppearance];
    NSAppearanceName matched = [appearance bestMatchFromAppearancesWithNames:@[NSAppearanceNameAqua, NSAppearanceNameDarkAqua]];
    return [matched isEqualToString:NSAppearanceNameDarkAqua];
  }

  RGBValues GetWindowColorForMode(ImTheme::ThemeMode theme) {
    @autoreleasepool {
      [NSApplication sharedApplication];
      __block RGBValues result = { 0.0f, 0.0f, 0.0f };
      __block CGFloat red = 0.0f, green = 0.0f, blue = 0.0f, alpha = 1.0f;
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

  RGBValues GetTextColorForMode(ImTheme::ThemeMode theme) {
    @autoreleasepool {
      [NSApplication sharedApplication];
      __block RGBValues result = { 0.0f, 0.0f, 0.0f };
      __block CGFloat red = 0.0f, green = 0.0f, blue = 0.0f, alpha = 1.0f;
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
      __block RGBValues result = { 0.0f, 0.0f, 0.0f };
      __block CGFloat red = 0.0f, green = 0.0f, blue = 0.0f, alpha = 1.0f;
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
  #elif (defined(__linux__) && !defined(__ANDROID__))
  bool gtkinit = false;
  bool gtkok = false;

  bool ensureGtk() {
    if (!gtkinit) {
      gtkinit = true;
      gtkok = gtk_init_check(nullptr, nullptr);
      if (gtkok) {
        setlocale(LC_NUMERIC, "C");
      }
    }
    return gtkok;
  }

  bool isDarkTheme() {
    if (!ensureGtk()) {
      return false;
    }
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

  RGBValues GetWindowColorForMode(ImTheme::ThemeMode theme) {
    bool isLightTheme = (theme == ImTheme::ThemeMode::Light);
    RGBValues result = { 0.0f, 0.0f, 0.0f };
    GdkRGBA rgbColor = { 0.0f, 0.0f, 0.0f, 1.0f };
    if (isLightTheme) gdk_rgba_parse(&rgbColor, "#fafafb");
    else gdk_rgba_parse(&rgbColor, "#222226");
    result.red = (float)rgbColor.red;
    result.green = (float)rgbColor.green;
    result.blue = (float)rgbColor.blue;
    return result;
  }

  RGBValues GetTextColorForMode(ImTheme::ThemeMode theme) {
    bool isLightTheme = (theme == ImTheme::ThemeMode::Light);
    RGBValues result = { 0.0f, 0.0f, 0.0f };
    GdkRGBA rgbColor = { 0.0f, 0.0f, 0.0f, 1.0f };
    if (isLightTheme) gdk_rgba_parse(&rgbColor, "#000006cc");
    else gdk_rgba_parse(&rgbColor, "#ffffff");
    result.red = (float)rgbColor.red;
    result.green = (float)rgbColor.green;
    result.blue = (float)rgbColor.blue;
    return result;
  }

  RGBValues GetAccentColor() {
    RGBValues result = { 0.0f, 0.0f, 0.0f };
    GdkRGBA rgbColor = { 0.0f, 0.0f, 0.0f, 1.0f };
    if (!ensureGtk()) {
      gdk_rgba_parse(&rgbColor, "#3584e4");
      result.red = (float)rgbColor.red;
      result.green = (float)rgbColor.green;
      result.blue = (float)rgbColor.blue;
      return result;
    }
    gtkinit = true;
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

  ThemeMode DetectSystemTheme() {
    #if defined(_WIN32)
    return isLightTheme() ? ThemeMode::Light : ThemeMode::Dark;
    #else
    return isDarkTheme() ? ThemeMode::Dark : ThemeMode::Light;
    #endif
  }

  void SetupImGuiTheme(ThemeMode theme) {
    RGBValues tc = GetTextColorForMode(theme);
    RGBValues ac = GetAccentColor();
    RGBValues wc = GetWindowColorForMode(theme);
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
  }

  void SetupImGuiTheme() {
    SetupImGuiTheme(DetectSystemTheme());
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
  }

} // namespace ImTheme
