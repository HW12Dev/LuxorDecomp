#include "uisubsystem.h"
#include "uiwidget.h"

#if __cpp_static_assert && 0

#define CLASS_SIZE_CHECK(clazz, size) static_assert(sizeof(clazz) == size, #clazz " is the wrong size! Expected " #size);

CLASS_SIZE_CHECK(uiWidget, 0x6C);
CLASS_SIZE_CHECK(uiVisualWidget, 0x110);

CLASS_SIZE_CHECK(uiButton, 0x29C);
CLASS_SIZE_CHECK(uiProgressBar, 0x134);

CLASS_SIZE_CHECK(uiDialog, 0x84);

#endif