#include <imgm.h>

/// General API functions

GMFUNC(__imgui_create_context) {
	Result.kind = VALUE_PTR;
	Result.ptr = ImGui::CreateContext();
}

GMFUNC(__imgui_destroy_context) {
	void* ctx = YYGetPtr(arg, 0);

	ImGui::DestroyContext((ImGuiContext*)ctx);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_get_current_context) {
	Result.kind = VALUE_PTR;
	Result.ptr = ImGui::GetCurrentContext();
}

GMFUNC(__imgui_set_current_context) {
	void* ctx = YYGetPtr(arg, 0);

	ImGui::SetCurrentContext((ImGuiContext*)ctx);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_debug_log) {
	const char* fmt = YYGetString(arg, 0);

	ImGui::DebugLog("%s" ,fmt);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_debug_start_item_picker) {
	ImGui::DebugStartItemPicker();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_debug_flash_style_color) {
	ImGuiCol idx = YYGetReal(arg, 0);

	ImGui::DebugFlashStyleColor(idx);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_debug_text_encoding) {
	const char* text = YYGetString(arg, 0);

	ImGui::DebugTextEncoding(text);
	Result.kind = VALUE_UNDEFINED;
}



GMFUNC(__imgui_show_demo_window) {
	bool open = YYGetBool(arg, 0);
	GMDEFAULT(undefined);

	bool* p_open = &open;
	if (!open) {
		if ((&arg[0])->kind == VALUE_UNDEFINED) {
			p_open = nullptr;
		}
	}

	ImGui::ShowDemoWindow(p_open);
	Result.kind = VALUE_BOOL;
	Result.val = open;
}

GMFUNC(__imgui_show_metrics_window) {
	bool open = YYGetBool(arg, 0);
	GMDEFAULT(undefined);

	bool* p_open = &open;
	if (!open) {
		if ((&arg[0])->kind == VALUE_UNDEFINED) {
			p_open = nullptr;
		}
	}

	ImGui::ShowMetricsWindow(p_open);
	Result.kind = VALUE_BOOL;
	Result.val = open;
}

GMFUNC(__imgui_show_debug_log_window) {
	bool open = YYGetBool(arg, 0);
	GMDEFAULT(undefined);

	bool* p_open = &open;
	if (!open) {
		if ((&arg[0])->kind == VALUE_UNDEFINED) {
			p_open = nullptr;
		}
	}

	ImGui::ShowDebugLogWindow(p_open);
	Result.kind = VALUE_BOOL;
	Result.val = open;
}

GMFUNC(__imgui_show_id_stack_tool_window) {
	GMOVERRIDE(ShowIDStackToolWindow)
	bool open = YYGetBool(arg, 0);
	GMDEFAULT(undefined)

	bool* p_open = &open;
	if (!open) {
		if ((&arg[0])->kind == VALUE_UNDEFINED) {
			p_open = nullptr;
		}
	}

	ImGui::ShowIDStackToolWindow(p_open);
	Result.kind = VALUE_BOOL;
	Result.val = open;
}

GMFUNC(__imgui_show_about_window) {
	bool open = YYGetBool(arg, 0);
	GMDEFAULT(undefined);

	bool* p_open = &open;
	if (!open) {
		if ((&arg[0])->kind == VALUE_UNDEFINED) {
			p_open = nullptr;
		}
	}

	ImGui::ShowAboutWindow(p_open);
	Result.kind = VALUE_BOOL;
	Result.val = open;
}

GMFUNC(__imgui_show_style_editor) {
	ImGui::ShowStyleEditor();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_show_style_selector) {
	const char* label = YYGetString(arg, 0);

	Result.kind = VALUE_BOOL;
	Result.val = ImGui::ShowStyleSelector(label);
}

GMFUNC(__imgui_show_font_selector) {
	const char* label = YYGetString(arg, 0);

	ImGui::ShowFontSelector(label);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_show_user_guide) {
	ImGui::ShowUserGuide();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_get_version) {
	GMOVERRIDE(GetVersion);

	Result.kind = VALUE_STRING;
	YYCreateString(&Result, ImGui::GetVersion());
}

GMFUNC(__imgui_push_id) {
	GMOVERRIDE(PushID)
	RValue* id = &arg[0];
	GMHINT(String|Real);

	Result.kind = VALUE_UNDEFINED;
	if (id->kind == VALUE_STRING) {
		ImGui::PushID(id->GetString());
		return;
	}
	ImGui::PushID(static_cast<int>(id->val));
}

GMFUNC(__imgui_pop_id) {
	GMOVERRIDE(PopID)
	ImGui::PopID();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_get_id) {
	GMOVERRIDE(GetID)
	const char* str_id = YYGetString(arg, 0);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetID(str_id);
}

GMFUNC(__imgui_push_item_flag) {
	ImGuiItemFlags item_flag = static_cast<ImGuiItemFlags>(YYGetInt64(arg, 0));
	GMHINT(ImGuiItemFlags)
	bool enabled = YYGetBool(arg, 1);

	ImGui::PushItemFlag(item_flag, enabled);

	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_pop_item_flag) {
	ImGui::PopItemFlag();

	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_begin_disabled) {
	bool disabled = YYGetBool(arg, 0);
	GMDEFAULT(true);

	ImGui::BeginDisabled(disabled);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_end_disabled) {
	ImGui::EndDisabled();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_is_item_hovered) {
	ImGuiHoveredFlags flags = static_cast<ImGuiHoveredFlags>(YYGetReal(arg, 0));
	GMDEFAULT(ImGuiHoveredFlags.None);

	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemHovered(flags);
}

GMFUNC(__imgui_is_item_active) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemActive();
}

GMFUNC(__imgui_is_item_focused) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemFocused();
}

GMFUNC(__imgui_is_item_clicked) {
	ImGuiMouseButton mouse_button = static_cast<ImGuiMouseButton>(YYGetReal(arg, 0));
	GMDEFAULT(ImGuiMouseButton.Left);

	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemClicked(mouse_button);
}

GMFUNC(__imgui_is_item_disabled) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemDisabled();
}

GMFUNC(__imgui_is_item_visible) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemVisible();
}

GMFUNC(__imgui_is_item_edited) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemEdited();
}

GMFUNC(__imgui_is_item_activated) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemActivated();
}

GMFUNC(__imgui_is_item_deactivated) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemDeactivated();
}

GMFUNC(__imgui_is_item_deactivated_after_edit) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemDeactivatedAfterEdit();
}

GMFUNC(__imgui_is_item_toggled_open) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsItemToggledOpen();
}

GMFUNC(__imgui_is_any_item_hovered) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsAnyItemHovered();
}

GMFUNC(__imgui_is_any_item_active) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsAnyItemActive();
}

GMFUNC(__imgui_is_any_item_focused) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsAnyItemFocused();
}

GMFUNC(__imgui_get_item_id) {
	GMOVERRIDE(GetItemID)
	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetItemID();
}

GMFUNC(__imgui_get_item_rect_min_x) {
	GMOVERRIDE(GetItemRectMinX);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetItemRectMin().x;
}

GMFUNC(__imgui_get_item_rect_min_y) {
	GMOVERRIDE(GetItemRectMinY);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetItemRectMin().y;
}

GMFUNC(__imgui_get_item_rect_max_x) {
	GMOVERRIDE(GetItemRectMaxX);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetItemRectMax().x;
}

GMFUNC(__imgui_get_item_rect_max_y) {
	GMOVERRIDE(GetItemRectMaxY);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetItemRectMax().y;
}

GMFUNC(__imgui_get_item_rect_size_width) {
	GMOVERRIDE(GetItemRectSizeWidth);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetItemRectSize().x;
}

GMFUNC(__imgui_get_item_rect_size_height) {
	GMOVERRIDE(GetItemRectSizeHeight);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetItemRectSize().y;
}

GMFUNC(__imgui_set_next_item_allow_overlap) {
	ImGui::SetNextItemAllowOverlap();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_begin_item_tooltip) {
	Result.kind = VALUE_BOOL;
	Result.val = ImGui::BeginItemTooltip();
}

GMFUNC(__imgui_set_item_tooltip) {
	const char* text = YYGetString(arg, 0);
	ImGui::SetItemTooltip("%s", text);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_is_rect_visible) {
	float x1 = static_cast<float>(YYGetReal(arg, 0));
	float y1 = static_cast<float>(YYGetReal(arg, 1));
	float x2 = static_cast<float>(YYGetReal(arg, 2));
	float y2 = static_cast<float>(YYGetReal(arg, 3));

	Result.kind = VALUE_BOOL;
	Result.val = ImGui::IsRectVisible(ImVec2(x1, y1), ImVec2(x2, y2));
}

GMFUNC(__imgui_get_time) {
	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetTime();
}

GMFUNC(__imgui_get_frame_count) {
	Result.kind = VALUE_REAL;
	Result.val = ImGui::GetFrameCount();
}

GMFUNC(__imgui_calc_text_width) {
	const char* text = YYGetString(arg, 0);
	bool hide_text_after_double_hash = YYGetBool(arg, 1);
	GMDEFAULT(false);
	float wrap_width = YYGetFloat(arg, 2);
	GMDEFAULT(-1);
	GMOVERRIDE(CalcTextWidth);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::CalcTextSize(text, NULL, hide_text_after_double_hash, wrap_width).x;
}

GMFUNC(__imgui_calc_text_height) {
	const char* text = YYGetString(arg, 0);
	bool hide_text_after_double_hash = YYGetBool(arg, 1);
	GMDEFAULT(false);
	float wrap_width = YYGetFloat(arg, 2);
	GMDEFAULT(-1);
	GMOVERRIDE(CalcTextHeight);

	Result.kind = VALUE_REAL;
	Result.val = ImGui::CalcTextSize(text, NULL, hide_text_after_double_hash, wrap_width).y;
}

GMFUNC(__imgui_set_keyboard_focus_here) {
	int offset = static_cast<int>(YYGetReal(arg, 0));
	GMDEFAULT(0);

	ImGui::SetKeyboardFocusHere(offset);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_set_item_default_focus) {
	ImGui::SetItemDefaultFocus();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_config_flags_get) {
	GMOVERRIDE(ConfigFlagsGet);

	ImGuiIO& io = ImGui::GetIO();
	Result.kind = VALUE_REAL;
	Result.val = io.ConfigFlags;
}

GMFUNC(__imgui_ini_filename) {
	GMOVERRIDE(IniFilename)
	RValue* val = &arg[0];
	GMDEFAULT(undefined);
	GMHINT(String);

	ImGuiIO& io = ImGui::GetIO();
	if (val->kind == VALUE_STRING) {
		io.IniFilename = val->GetString();
	}

	Result.kind = VALUE_STRING;
	YYCreateString(&Result, io.IniFilename);
}

GMFUNC(__imgui_want_save_ini_settings) {
	GMOVERRIDE(WantSaveIniSettings);

	RValue* val = &arg[0];
	GMDEFAULT(undefined);
	GMHINT(Bool);

	ImGuiIO& io = ImGui::GetIO();
	if (val->kind != VALUE_UNDEFINED) {
		io.WantSaveIniSettings = val->asBool();
	}

	Result.kind = VALUE_BOOL;
	Result.val = io.WantSaveIniSettings;
}

GMFUNC(__imgui_set_clipboard_text) {
	const char* text = YYGetString(arg, 0);
	ImGui::SetClipboardText(text);

	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_get_clipboard_text) {
	Result.kind = VALUE_STRING;
	YYCreateString(&Result, ImGui::GetClipboardText());
}

GMFUNC(__imgui_load_ini_settings_from_disk) {
	RValue* ini_filename = &arg[0];
	GMDEFAULT(undefined)
	GMHINT(String);

	if (ini_filename->kind != VALUE_UNDEFINED) {
		ImGui::LoadIniSettingsFromDisk(ini_filename->GetString());
	}
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_load_ini_settings_from_memory) {
	RValue* ini_data = &arg[0];
	GMDEFAULT(undefined)
	GMHINT(String);

	if (ini_data->kind != VALUE_UNDEFINED) {
		ImGui::LoadIniSettingsFromMemory(ini_data->GetString(), 0);
	}

	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_save_ini_settings_to_disk) {
	RValue* ini_filename = &arg[0];
	GMDEFAULT(undefined)
	GMHINT(String);

	if (ini_filename->kind != VALUE_UNDEFINED) {
		ImGui::SaveIniSettingsToDisk(ini_filename->GetString());
	}

	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_save_ini_settings_to_memory) {
	size_t ini_data_size = 0;
    const char* ini_data = ImGui::SaveIniSettingsToMemory(&ini_data_size);

	Result.kind = VALUE_STRING;
	YYCreateString(&Result, ini_data);
}

GMFUNC(__imgui_clear_ini_settings) {
	ImGui::ClearIniSettings();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_config_flags_set) {
	GMOVERRIDE(ConfigFlagsSet);
	ImGuiConfigFlags flags = static_cast<ImGuiConfigFlags>(YYGetInt64(arg, 0));

	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags = flags;
}

GMFUNC(__imgui_config_flag_toggle) {
	GMOVERRIDE(ConfigFlagToggle);
	ImGuiConfigFlags flag = static_cast<ImGuiConfigFlags>(YYGetInt64(arg, 0));

	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags ^= flag;
	Result.kind = VALUE_BOOL;
	Result.val = io.ConfigFlags & flag;
}

GMFUNC(__imgui_get_main_viewport) {
	Result.kind = VALUE_PTR;
	Result.ptr = ImGui::GetMainViewport();
}

GMFUNC(__imgui_get_viewport_id) {
	GMOVERRIDE(GetViewportID);

	ImGuiViewport* vp = (ImGuiViewport*)YYGetPtr(arg, 0);
	GMHINT(ImGuiViewport);

	Result.kind = VALUE_INT32;
	Result.val = vp->ID;
	GMRETURNS(ImGuiID);
}

GMFUNC(__imgui_log_text) {
	const char* text = YYGetString(arg, 0);

	ImGui::LogText("%s", text);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_log_to_clipboard) {
	int auto_open_depth = static_cast<int>(YYGetReal(arg, 0));
	GMDEFAULT(-1);

	ImGui::LogToClipboard(auto_open_depth);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_log_to_tty) {
	GMOVERRIDE(LogToTTY)
	int auto_open_depth = static_cast<int>(YYGetReal(arg, 0));
	GMDEFAULT(-1);

	ImGui::LogToTTY(auto_open_depth);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_log_finish) {
	ImGui::LogFinish();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_log_buttons) {
	ImGui::LogButtons();
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_log_to_file) {
	int auto_open_depth = static_cast<int>(YYGetReal(arg, 0));
	GMDEFAULT(-1);
	RValue* filename = &arg[1];
	GMDEFAULT(undefined);
	const char* final_filename = NULL;
	if (filename->kind != VALUE_UNDEFINED) {
		final_filename = filename->GetString();
	}

	ImGui::LogToFile(auto_open_depth, final_filename);
	Result.kind = VALUE_UNDEFINED;
}

GMFUNC(__imgui_set_next_frame_want_capture_keyboard) {
	GMOVERRIDE(SetNextFrameWantCaptureKeyboard);
	RValue* val = &arg[0];
	GMDEFAULT(undefined);
	GMHINT(Bool);

	Result.kind = VALUE_UNDEFINED;

	if (val->kind != VALUE_UNDEFINED) {
		ImGui::SetNextFrameWantCaptureKeyboard(val->asBool());
	}
}

GMFUNC(__imgui_set_next_frame_want_capture_mouse) {
	GMOVERRIDE(SetNextFrameWantCaptureMouse);
	RValue* val = &arg[0];
	GMDEFAULT(undefined);
	GMHINT(Bool);

	Result.kind = VALUE_UNDEFINED;

	if (val->kind != VALUE_UNDEFINED) {
		ImGui::SetNextFrameWantCaptureMouse(val->asBool());
	}
}

GMFUNC(__imgui_want_keyboard_capture) {
	GMOVERRIDE(WantKeyboardCapture);
	RValue* val = &arg[0];
	GMDEFAULT(undefined);
	GMHINT(Bool);

	ImGuiIO& io = ImGui::GetIO();
	if (val->kind != VALUE_UNDEFINED) {
		io.WantCaptureKeyboard = val->asBool();
	}

	Result.kind = VALUE_BOOL;
	Result.val = io.WantCaptureKeyboard;
}

GMFUNC(__imgui_want_mouse_capture) {
	GMOVERRIDE(WantMouseCapture);
	RValue* val = &arg[0];
	GMDEFAULT(undefined);
	GMHINT(Bool);

	ImGuiIO& io = ImGui::GetIO();
	if (val->kind != VALUE_UNDEFINED) {
		io.WantCaptureMouse = val->asBool();
	}

	Result.kind = VALUE_BOOL;
	Result.val = io.WantCaptureMouse;
}

GMFUNC(__imgui_want_text_input) {
	GMOVERRIDE(WantTextInput);
	RValue* val = &arg[0];
	GMDEFAULT(undefined);
	GMHINT(Bool);

	ImGuiIO& io = ImGui::GetIO();
	if (val->kind != VALUE_UNDEFINED) {
		io.WantTextInput = val->asBool();
	}

	Result.kind = VALUE_BOOL;
	Result.val = io.WantTextInput;
}

GMFUNC(__imgui_want_mouse_unless_popup_close) {
	GMOVERRIDE(WantMouseCaptureUnlessPopupClose);
	RValue* val = &arg[0];
	GMDEFAULT(undefined);
	GMHINT(Bool);

	ImGuiIO& io = ImGui::GetIO();
	if (val->kind != VALUE_UNDEFINED) {
		io.WantCaptureMouseUnlessPopupClose = val->asBool();
	}

	Result.kind = VALUE_BOOL;
	Result.val = io.WantCaptureMouseUnlessPopupClose;
}