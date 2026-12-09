#include "visualisor.h"
#include "raylib.h"

void visualisenodes(node_t *nodes[], u64 size){
  double xmin = 5000, xmax, ymin = 5000, ymax;
  for(u64 i = 0; nodes[i]->longitude || nodes[i]->latitude; ++i){
    if(nodes[i]->amountOfConnects < 2) continue;
    xmin = xmin > nodes[i]->longitude ? nodes[i]->longitude : xmin;
    ymin = ymin > nodes[i]->latitude  ? nodes[i]->latitude  : ymin;
    xmax = xmax < nodes[i]->longitude ? nodes[i]->longitude : xmax;
    ymax = ymax < nodes[i]->latitude  ? nodes[i]->latitude  : ymax;
  }

  double xcenter = (xmax + xmin) / 2;
  double ycenter = (ymax + ymin) / 2;
  double xdiff = xmax - xmin;
  double ydiff = ymax - ymin;

  
  SetTraceLogLevel(LOG_NONE);
  InitWindow(MINWIDTH, MINHEIGHT, WINDOWTITLE_NODE);
  SetWindowState(FLAG_WINDOW_RESIZABLE);
  SetWindowMinSize(MINWIDTH, MINHEIGHT);
  SetTargetFPS(TARGET_FPS);
  while(!WindowShouldClose()){
    double renderx = GetRenderWidth();
    double rendery = GetRenderHeight();
    double xscale = renderx/xdiff;
    double yscale = rendery/ydiff;
    double scale = xscale < yscale ? xscale : yscale;
    
    BeginDrawing();
    ClearBackground(RAYWHITE);

    for(u64 i = 0; i < size; ++i){
      if(nodes[i]->amountOfConnects < 2) continue;
      DrawCircle(
        (nodes[i]->longitude - xcenter)*scale + renderx / 2,
        -(nodes[i]->latitude - ycenter)*scale + rendery / 2,
        NODE_RADIUS, NODE_COLOR);
    }
    EndDrawing();
  }
  CloseWindow();
  return;
}
