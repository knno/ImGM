namespace ImTheme {

  enum class ThemeMode : int {
    Light = 0,
    Dark = 1
  };

  ThemeMode DetectWindowsTheme();

  void SetupImGuiTheme();
  void SetupImGuiTheme(ThemeMode theme);

} // namespace ImTheme

