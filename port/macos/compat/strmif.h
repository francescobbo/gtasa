// DirectShow (movie playback), only what the window proc uses.
#pragma once
#include "objbase.h"
typedef enum _FilterState { State_Stopped = 0, State_Paused = 1, State_Running = 2 } FILTER_STATE;
typedef LONG_PTR OAHWND;
typedef LONG OAEVENT;
// LONG in the SDK; LONG_PTR here because the window proc binds a reference to its LPARAM.
typedef LONG_PTR OAFilterState;
typedef double REFTIME;
