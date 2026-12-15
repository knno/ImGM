#if defined(_WIN32) || defined(OS_Windows)
#pragma warning(disable: 4244)
#include <tchar.h>
#include <d3d11.h>
#else
using TCHAR = char;
#ifndef _T
#define _T(x) x
#endif
#endif

#include <cstdlib>
#include <cstring>
#include <string>
#include <imgui_impl_gm.h>
#include <imgm.h>

bool g_ImGuiInitialized;

char g_InputBuf[INPUT_SIZE];
RValue g_Copy;

#if defined(_WIN32) || defined(OS_Windows)
ID3D11Device* g_pd3dDevice;
ID3D11DeviceContext* g_pd3dDeviceContext;
ID3D11ShaderResourceView* g_pView;
#endif

ImGuiGFlags g_ImGuiGFlags;
int g_KeepAlive;

YYRunnerInterface gs_runnerInterface;
YYRunnerInterface* g_pYYRunnerInterface;

GMEXPORT void YYExtensionInitialise(const struct YYRunnerInterface* _pFunctions, size_t _functions_size) {
	if (_functions_size < sizeof(YYRunnerInterface)) {
		memcpy(&gs_runnerInterface, _pFunctions, _functions_size);
	} else {
		memcpy(&gs_runnerInterface, _pFunctions, sizeof(YYRunnerInterface));
	}
	g_pYYRunnerInterface = &gs_runnerInterface;

	WriteLog("Successfully initialized runner interface");
	return;
}
