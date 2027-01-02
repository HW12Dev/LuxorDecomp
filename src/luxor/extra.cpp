#include "uiwidget.h"

#include "logger.h"

#include "decomphelpers.h"

int debugprintfont = -1;

void dumpWidgetTree(uiWidget* widget, int depth)
{
  int i;
  for(i = 0; i < depth; i++) printf("\t");
  printf("%s: %s, X: %i Y: %i Depth: %u Flags: %u", widget->name, widget->getType(), widget->x_pos, widget->y_pos, widget->depth, widget->flags);

  if(strcmp(widget->getType(), "uiButton") == 0)
  {
    uiButton* w = (uiButton*)widget;
    printf(" psys: \"%s\" click: \"%s\" highlight: \"%s\"", w->particlesystem, w->clicksound, w->highlightsound);
  }

  printf("\n");
  for(i = 0; i < depth; i++) printf("\t");
  printf("{\n");

  for(_WidgetList_s* child = widget->children; child; child = child->next)
  {
    if (child->obj)
    {
      dumpWidgetTree(child->obj, depth+1);
    }
    else
    {
      for(i = 0; i < depth; i++) printf("\t");
      printf("null\n");
    }
  }

  for(i = 0; i < depth; i++) printf("\t");
  printf("}\n");
}
