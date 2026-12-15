#pragma once

// The following includes are required
// Little modifications may be necessary. They are initially copied using:
// imgm modules:copy --gm

#include <YYRunnerInterface.h>
#include <Ref.h>
#if !defined(_WIN32) && !defined(OS_Windows)
inline CInstance* YYGML_FindInstance(const YYRValue&) { return nullptr; }
#endif
#include <YYRValue.h>