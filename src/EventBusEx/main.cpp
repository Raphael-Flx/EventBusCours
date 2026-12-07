#include "cpu-engine/cpu-engine.h"
#include "App.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    CPU_RUN(1024, 518, false, false);
    return 0;
}
