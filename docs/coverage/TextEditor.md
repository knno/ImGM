# TextEditor Coverage

**Coverage:** 56% (32/57)


## Wrappers

These are the wrappers of functions generated for TextEditor.

| Wrapper | Covered | Wrapper Location | Note |
|---------|---------|------------------|------|
| `TextEditor.SetLanguageDefinition` | ✅ | - | Use `editor.SetLanguage` |
| `TextEditor.GetLanguageDefinition` | ❌ | - | - |
| `TextEditor.GetPalette` | ✅ | - | Use `editor.GetPaletteColor` |
| `TextEditor.SetPalette` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L519) | - |
| `TextEditor.SetErrorMarkers` | ❌ | - | - |
| `TextEditor.SetBreakpoints` | ❌ | - | - |
| `TextEditor.Render` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L116) | - |
| `TextEditor.SetText` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L68) | - |
| `TextEditor.GetText` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L80) | - |
| `TextEditor.SetTextLines` | ❌ | - | - |
| `TextEditor.GetTextLines` | ❌ | - | - |
| `TextEditor.GetSelectedText` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L238) | - |
| `TextEditor.GetCurrentLineText` | ❌ | - | - |
| `TextEditor.GetTotalLines` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L297) | - |
| `TextEditor.IsOverwrite` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L363) | - |
| `TextEditor.SetReadOnly` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L148) | - |
| `TextEditor.IsReadOnly` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L136) | - |
| `TextEditor.IsTextChanged` | ❌ | - | - |
| `TextEditor.IsCursorPositionChanged` | ❌ | - | - |
| `TextEditor.IsColorizerEnabled` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L493) | - |
| `TextEditor.SetColorizerEnable` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L505) | - |
| `TextEditor.GetCursorPosition` | ✅ | - | Supported with suffix (Line, Column) |
| `TextEditor.SetCursorPosition` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L250) | - |
| `TextEditor.SetHandleMouseInputs` | ❌ | - | - |
| `TextEditor.IsHandleMouseInputsEnabled` | ❌ | - | - |
| `TextEditor.SetHandleKeyboardInputs` | ❌ | - | - |
| `TextEditor.IsHandleKeyboardInputsEnabled` | ❌ | - | - |
| `TextEditor.SetImGuiChildIgnored` | ❌ | - | - |
| `TextEditor.IsImGuiChildIgnored` | ❌ | - | - |
| `TextEditor.SetShowWhitespaces` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L479) | - |
| `TextEditor.IsShowingWhitespaces` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L467) | - |
| `TextEditor.SetTabSize` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L453) | - |
| `TextEditor.GetTabSize` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L441) | - |
| `TextEditor.InsertText` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L427) | - |
| `TextEditor.MoveUp` | ❌ | - | - |
| `TextEditor.MoveDown` | ❌ | - | - |
| `TextEditor.MoveLeft` | ❌ | - | - |
| `TextEditor.MoveRight` | ❌ | - | - |
| `TextEditor.MoveTop` | ❌ | - | - |
| `TextEditor.MoveBottom` | ❌ | - | - |
| `TextEditor.MoveHome` | ❌ | - | - |
| `TextEditor.MoveEnd` | ❌ | - | - |
| `TextEditor.SetSelectionStart` | ❌ | - | - |
| `TextEditor.SetSelectionEnd` | ❌ | - | - |
| `TextEditor.SetSelection` | ✅ | - | Use `editor.SelectLine` |
| `TextEditor.SelectWordUnderCursor` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L202) | - |
| `TextEditor.SelectAll` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L189) | - |
| `TextEditor.HasSelection` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L177) | - |
| `TextEditor.Copy` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L375) | - |
| `TextEditor.Cut` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L401) | - |
| `TextEditor.Paste` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L388) | - |
| `TextEditor.Delete` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L414) | - |
| `TextEditor.CanUndo` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L311) | - |
| `TextEditor.CanRedo` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L323) | - |
| `TextEditor.Undo` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L335) | - |
| `TextEditor.Redo` | ✅ | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L348) | - |


## Custom Wrappers

These are non-standard functions made specifically for TextEditor.

| Wrapper | Wrapper Location | Note |
|---------|------------------|------|
| `TextEditor.Cleanup` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L50) | - |
| `TextEditor.Create` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L11) | - |
| `TextEditor.Destroy` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L32) | - |
| `TextEditor.GetCursorPosColumn` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L282) | - |
| `TextEditor.GetCursorPosLine` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L267) | - |
| `TextEditor.GetPaletteColor` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L542) | - |
| `TextEditor.IsTextModified` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L163) | - |
| `TextEditor.SelectLine` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L215) | - |
| `TextEditor.SetLanguage` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L92) | - |
| `TextEditor.SetPaletteColor` | [text_editor_wrappers_gm.cpp](https://github.com/knno/ImGM/blob/main/src/dll/imext/text_editor/wrappers/text_editor_wrappers_gm.cpp#L565) | - |