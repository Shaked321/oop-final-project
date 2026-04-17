#include <iostream>
#include "cli.h"

#define   _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#ifdef _DEBUG
#ifndef DBG_NEW
#define DBG_NEW new ( _NORMAL_BLOCK , FILE , LINE )
#define new DBG_NEW
#endif
#endif  // _DEBUG


int main()
{
    runApp();
    _CrtDumpMemoryLeaks();
}