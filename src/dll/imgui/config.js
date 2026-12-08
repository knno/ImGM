const alternativeSupport = {
    note: "Supported with alternative",
    supported: true,
}

const internalSupport = {
    note: "Supported internally",
    supported: true,
}

const XYWrappers = {
    note: "Supported with suffix (X, Y)",
    supported: true,
}

const WHWrappers = {
    note: "Supported with suffix (Width, Height)",
    supported: true,
}


export default {
    apiIgnore: {
        enums: [
            "ImGuiKey",
            "ImDrawListFlags_",
        ],
    },

    docs: {
        wrappers: {
            "NewFrame": internalSupport,
            "EndFrame": internalSupport,
            "Render": internalSupport,
            "GetDrawData": internalSupport,

            "GetWindowPos": XYWrappers,
            "GetWindowSize": WHWrappers,

            "GetCursorScreenPos": XYWrappers,
            "GetCursorPos": XYWrappers,
            "GetCursorStartPos": XYWrappers,
            "GetMousePos": XYWrappers,
            "GetMousePosOnOpeningCurrentPopup": XYWrappers,
            "GetMouseDragDelta": XYWrappers,
            "GetMouseCursor": internalSupport,
            "SetMouseCursor": internalSupport,

            "ImageWithBg": {
                note: "Use `ImGui.Surface` or `ImGui.Image`",
                supported: true,
            },
            "DragScalar": {
                note: "Use `ImGui.DragFloat` or `ImGui.DragInt`",
                supported: true,
            },
            "DragScalarN": {
                note: "Use `ImGui.DragFloatN` or `ImGui.DragIntN`",
                supported: true,
            },
            "SliderScalar": {
                note: "Use `ImGui.SlideFloat` or `ImGui.SlideInt`",
                supported: true,
            },
            "SliderScalarN": {
                note: "Use `ImGui.SlideFloatN` or `ImGui.SlideIntN`",
                supported: true,
            },
            "VSliderScalar": {
                note: "Use `ImGui.VSliderFloat` or `ImGui.VSliderInt`",
                supported: true,
            },
            "InputScalar": {
                note: "Use `ImGui.InputFloat` or `ImGui.InputInt`",
                supported: true,
            },
            "InputScalarN": {
                note: "Use `ImGui.InputFloatN` or `ImGui.InputIntN`",
                supported: true,
            },

            "TextV": alternativeSupport,
            "TextColoredV": alternativeSupport,
            "TextDisabledV": alternativeSupport,
            "TextWrappedV": alternativeSupport,
            "LabelTextV": alternativeSupport,
            "BulletTextV": alternativeSupport,
            "TreeNodeV": alternativeSupport,
            "TreeNodeExV": alternativeSupport,
            "SetTooltipV": alternativeSupport,
            "SetItemTooltipV": alternativeSupport,
            "LogTextV": alternativeSupport,
            "DebugLogV": alternativeSupport,

            "GetItemRectMin": XYWrappers,
            "GetItemRectMax": XYWrappers,
            "GetItemRectSize": WHWrappers,

            "CalcTextSize": {
                note: "Use `ImGui.CalcTextWidth` or `ImGui.CalcTextHeight`",
                supported: true,
            },
            "GetStyleColorVec4": {
                note: "Use `ImGui.GetStyleColor`",
                supported: true,
            },

            "UpdatePlatformWindows": internalSupport,
            "RenderPlatformWindowsDefault": internalSupport,
            "DestroyPlatformWindows": internalSupport,

            "GetWindowContentRegionMax": XYWrappers,
            "GetWindowContentRegionMin": XYWrappers,
            "GetContentRegionMax": XYWrappers,
            "GetContentRegionAvail": XYWrappers,
        },
    },
}