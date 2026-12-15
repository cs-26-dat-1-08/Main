/*
    A program for finding paths for road salting algorithmically in Aalborg Municipiality
    Copyright (C) 2026
      Anas Ahmed Yusuf
      Asger Peter Fuglsbjerg
      Jonatan Bjørn Rasmussen
      Magnus Hjortshøj Jørgensen
      Nikolaj Frederik Faurboe Horn

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU Affero General Public License as published
    by the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Affero General Public License for more details.

    You should have received a copy of the GNU Affero General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
