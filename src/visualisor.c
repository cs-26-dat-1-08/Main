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
#include "stdlib.h"

#define DRAW_SCALE 10000

void visualise_nodes(node_t *nodes[], u64 size){
  double xmin = 5000, xmax, ymin = 5000, ymax;
  for(u64 i = 0; nodes[i]->longitude || nodes[i]->latitude; ++i){
    if(nodes[i]->amountOfConnects < 1) continue;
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
    int node_radius = scale/DRAW_SCALE*NODE_RADIUS+1;
    scale *= 0.95; // så der er lidt mellemrum før kanterne
    
    BeginDrawing();
    ClearBackground(RAYWHITE);

    for(u64 i = 0; i < size; ++i){
      if(nodes[i]->amountOfConnects < 2) continue;
      DrawCircle(
        (nodes[i]->longitude - xcenter)*scale + renderx / 2,
        -(nodes[i]->latitude - ycenter)*scale + rendery / 2,
        node_radius, NODE_COLOR);
    }
    EndDrawing();
  }
  CloseWindow();
  return;
}

void visualise_roads(node_t *nodes[], u64 size, u64 arg_count, ... ) {
  double xmin = 5000, xmax, ymin = 5000, ymax;

  // Danner et 'canvas' som kan rumme alle kordinater
  for(u64 i = 0; nodes[i]->longitude || nodes[i]->latitude; ++i){
    if(nodes[i]->amountOfConnects < 1) continue;
    xmin = xmin > nodes[i]->longitude ? nodes[i]->longitude : xmin;
    ymin = ymin > nodes[i]->latitude  ? nodes[i]->latitude  : ymin;
    xmax = xmax < nodes[i]->longitude ? nodes[i]->longitude : xmax;
    ymax = ymax < nodes[i]->latitude  ? nodes[i]->latitude  : ymax;
  }

  // finder midten
  double xcenter = (xmax + xmin) / 2;
  double ycenter = (ymax + ymin) / 2;
  double xdiff = xmax - xmin;
  double ydiff = ymax - ymin;

  SetTraceLogLevel(LOG_NONE); // Fjerner logbeskeder
  InitWindow(MINWIDTH, MINHEIGHT, WINDOWTITLE_EDGE); // Laver vinduet, og klargører raylibs grafiksystem
  SetWindowState(FLAG_WINDOW_RESIZABLE); // Gør det muligt at ændre størelsen mens programmet kører
  SetWindowMinSize(MINWIDTH, MINHEIGHT); // Sætter en nedre grænse for brugeren i forhold til størelsen af vinduet.
  SetTargetFPS(TARGET_FPS); // Setter programmets FPS så den ikke kører for ofte (Tager meget processorkraft).


  // initialiser argument list
  va_list ap;
  va_start(ap, arg_count);

  // tilføj alle road_sets fra argumenterne til et array
  road_set_t road_sets[arg_count];
  for (u64 i = 0; i < arg_count; i++) {
    road_sets[i] = va_arg(ap, road_set_t);
  }

  road_set_t current_set;

  // Hoved loop som kører indtil brugeren lukker for programmet
  while(!WindowShouldClose()){

    // Beregner en skaleringsfaktor, så det altid kan være i vinduet
    // Er i while-loopet så vinduet kan resizes
    double renderx = GetRenderWidth();
    double rendery = GetRenderHeight();
    double xscale = renderx/xdiff;
    double yscale = rendery/ydiff;
    double scale = xscale < yscale ? xscale : yscale;
    int line_thickness = scale/DRAW_SCALE+1;
    scale *= 0.95; // så der er lidt mellemrum før kanterne

    BeginDrawing(); // gør canvas klar til at blive tegnet på
    ClearBackground(RAYWHITE); // maler baggrunden hvid

    // gentag for hver road_set
    for (int i = 0; i < arg_count; i++) {
      current_set = road_sets[i];

      int h = 0;
      // for loop til at tegne alle roads
      for(u64 i = 0; i < current_set.roads_size; ++i){

        // finder den forrige node, og tegner imellem de 2
        for (u64 j = 1; j < current_set.roads[i]->nodeAmount; ++j) {

          // henter id'erne for de to sammenhængende nodes
          nid_t prev = current_set.roads[i]->nodeIds[j-1]; // prev for previous
          nid_t curr = current_set.roads[i]->nodeIds[j]; // curr for current

          // finder den specifikke node ud fra id'et
          node_t **node_prev = node_from_id(nodes, size, prev);
          node_t **node_curr = node_from_id(nodes, size, curr);
          // tjekker efter NULL
          if (node_prev == NULL) continue;
          if (node_curr == NULL) continue;

          // definere node-pointeren
          node_t *prev_node = *node_prev;
          node_t *current_node = *node_curr;

          // lav vejene regnbuefarvet hvis farve er BLANK
          Color edge;
          if (ColorToInt(current_set.color) == ColorToInt(BLANK)) {
            edge = ColorFromHSV(++h, 1, 1);
          } else {
            edge = current_set.color;
          }

          int startPosX =  (current_node->longitude - xcenter)*scale + renderx / 2;
          int startPosY = -(current_node->latitude  - ycenter)*scale + rendery / 2;
          int endPosX   =  (   prev_node->longitude - xcenter)*scale + renderx / 2;
          int endPosY   = -(   prev_node->latitude  - ycenter)*scale + rendery / 2;

          Vector2 startPos = {.x = startPosX, .y = startPosY};
          Vector2 endPos   = {.x = endPosX,   .y = endPosY};
          
          // Tegner linjen mellem nodes
          DrawLineEx(startPos, endPos, line_thickness, edge);
        }
      }
    }
    EndDrawing();
  }
  CloseWindow();
  
  va_end(ap);

  return;
}
