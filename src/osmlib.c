/*
    <one line to give the program's name and a brief idea of what it does.>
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

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <libxml/parser.h>
#include "geodesic.h"

#include "osmlib.h"

#define CONST_A 6378137.0f
#define CONST_F 1/298.257223563f

void buildnode(node_t *awesome, xmlNode *node){
  xmlChar* tmp1 = xmlGetProp(node, (const xmlChar*)"id");
  xmlChar* tmp2 = xmlGetProp(node, (const xmlChar*)"lat");
  xmlChar* tmp3 = xmlGetProp(node, (const xmlChar*)"lon");
  awesome->id = (nid_t)atol((char*)tmp1);
  awesome->latitude = atof((char*)tmp2);
  awesome->longitude = atof((char*)tmp3);
  free(tmp1);
  free(tmp2);
  free(tmp3);
}

int validroad(road_t *awesome, xmlNode *node){
  for (xmlNode *roadchild = node->children; roadchild; roadchild = roadchild->next){
    if(strcmp((char*)roadchild->name, "tag")) continue;
    xmlChar *tmp1 = xmlGetProp(roadchild, (const xmlChar*)"k");
    if(strcmp((char*)tmp1, "highway") == 0){
      char *tmp2 = (char*)xmlGetProp(roadchild, (const xmlChar*)"v");
      if(strcmp(tmp2, "motorway") == 0){
        // Håndteres ikke af kommunen
        awesome->prio = 4;
      } else if(strcmp(tmp2, "trunk") == 0){
        awesome->prio = 1;
      } else if(strcmp(tmp2, "primary") == 0){
        awesome->prio = 1;
      } else if(strcmp(tmp2, "secondary") == 0){
        awesome->prio = 1;
      } else if(strcmp(tmp2, "tertiary") == 0){
        awesome->prio = 2;
      } else if(strcmp(tmp2, "unclassified") == 0){
        awesome->prio = 4;
      } else if(strcmp(tmp2, "residential") == 0){
        awesome->prio = 4;
      } else if(strcmp(tmp2, "motorway_link") == 0){
        // Håndteres ikke af kommunen
        awesome->prio = 4;
      } else if(strcmp(tmp2, "trunk_link") == 0){
        awesome->prio = 1;
      } else if(strcmp(tmp2, "primary_link") == 0){
        awesome->prio = 1;
      } else if(strcmp(tmp2, "secondary_link") == 0){
        awesome->prio = 1;
      } else if(strcmp(tmp2, "tertiary_link") == 0){
        awesome->prio = 2;
      } else if(strcmp(tmp2, "living_street") == 0){
        awesome->prio = 4;
      } else if(strcmp(tmp2, "service") == 0){
        awesome->prio = 4;
      } else if(strcmp(tmp2, "track") == 0){
        awesome->prio = 4;
      } else if(strcmp(tmp2, "busway") == 0){
        awesome->prio = 1;
      } else {
        // IKke en vej, vi håndterer
      }
      free(tmp2);
    }
    free(tmp1);
    if(awesome->prio) return 1;
  }
  return 0;
}

int compareNodes(const void *a, const void *b){
  nid_t tmp1 = (*(const node_t**)a)->id;
  nid_t tmp2 = (*(const node_t**)b)->id;
  if(tmp1 > tmp2) return 1;
  if(tmp1 < tmp2) return -1;
  return 0;
}
int compareRoads(const void *a, const void *b){
  nid_t tmp1 = (*(const road_t**)a)->id;
  nid_t tmp2 = (*(const road_t**)b)->id;
  if(tmp1 > tmp2) return 1;
  if(tmp1 < tmp2) return -1;
  return 0;
}

void buildroad(road_t *awesome, xmlNode *node){

  // get and assign road id
  xmlChar *tmp1 = xmlGetProp(node, (const xmlChar*)"id");
  awesome->id = (nid_t)atol((char*)tmp1);
  free(tmp1);

  nid_t ids[MAX_NODES_IN_ROAD];
  u64 count = 0;

  // iterate through each child element of road
  for (xmlNode *roadchild = node->children; roadchild; roadchild = roadchild->next){
    
    // continue early if child is not a node
    if(strcmp((char*)roadchild->name, "nd") != 0) continue;

    // get and assign node id
    xmlChar *tmp2 = xmlGetProp(roadchild, (const xmlChar*)"ref");
    ids[count] = (nid_t)atol((char*)tmp2);
    free(tmp2);
    
    ++count;
  }
  
  
  for(u64 i = 0; i < count; ++i)
    awesome->nodeIds[i] = ids[i];
  
  awesome->nodeAmount = count;

  return;
}

void setup(road_t *roads[], node_t *nodes[], char *filename){
  u64 nodeindex = 0, roadindex = 0;
  
  // xmlDoc *document = xmlReadFile(filename, NULL, 0);
  xmlDoc *document = xmlReadFile(filename, NULL, XML_PARSE_NOBLANKS);
  xmlNode *root = xmlDocGetRootElement(document);

  for (xmlNode *node = root->children; node; node = node->next) {
    switch (((char*) node->name)[0]){
      case 'n': // Node
        buildnode(nodes[nodeindex], node);
        ++nodeindex;
        break;
      case 'w': // Way
        if(!validroad(roads[roadindex], node)) break;
        buildroad(roads[roadindex], node);
        ++roadindex;
        break;
      case 'r': // Relation
        break;
    }
  }

  // Datasættet burde være sorteret, da det er sorteret efter ID når man downloader det, men for at være sikker, så kører vi lige qsort.
  qsort(nodes, nodeindex, sizeof(nodes[0]), compareNodes);  
  qsort(roads, roadindex, sizeof(nodes[0]), compareRoads);
  
  for (u64 i = 0; i < roadindex; ++i){
    node_t **fn, *foundNode;
    for (u64 j = 0; j < roads[i]->nodeAmount; ++j){
      fn = node_from_id(nodes, nodeindex, roads[i]->nodeIds[j]);
      if(fn == NULL) continue;
      foundNode = *fn;
      foundNode->connects[foundNode->amountOfConnects] = roads[i];
      ++foundNode->amountOfConnects;
    }
  }

  printf("BEFORE split\n");
  for (u64 i = 0; i < nodeindex; i++)
    printf("node %lld: %llu roads\n", (long long)nodes[i]->id, (unsigned long long)nodes[i]->amountOfConnects);
  // split roads at every intersection
  split_roads(nodes, nodeindex, roads, &roadindex);
  printf("After split\n");
  for (u64 i = 0; i < nodeindex; i++)
    printf("node %lld: %llu roads\n", (long long)nodes[i]->id,
           (unsigned long long)nodes[i]->amountOfConnects);
  // find and add length to each road
  for (u64 i = 0; i < roadindex; ++i) {

    roads[i]->length = find_length(nodes, nodeindex, roads[i]);
    printf("road %lld: %lld-%lld  %.1f m\n", (long long)roads[i]->id,
       (long long)roads[i]->nodeIds[0], (long long)roads[i]->nodeIds[1],
       roads[i]->length);
  }

  // Filtrerer yderligere nodes ud baseret på om de har en connection til en eller flere roads.
  uint count = 0;
  for (uint i = 0; i < nodeindex; ++i)
    if(nodes[i]->amountOfConnects > 1) ++count;
  node_t* newNodes[count];
  for (uint i = 0, j = 0; i < nodeindex; ++i){
    if(nodes[i]->amountOfConnects > 1){
      newNodes[j] = nodes[i];
      ++j;
    }
  }
  

  fprintf(stdout, "Total nodes: %lu\n", nodeindex);
  fprintf(stdout, "Total nodes: %u (Filtered)\n", count);
  fprintf(stdout, "Total roads: %lu (split)\n", roadindex);

  xmlFreeDoc(document);
  xmlCleanupParser();
  return;
}

double node_distance(node_t node1, node_t node2){
  //using https://geographiclib.sourceforge.io/C/doc/standalone.html
  double D;
  double lat1 = node1.latitude, lon1 = node1.longitude, lat2 = node2.latitude, lon2 = node2.longitude;
  struct geod_geodesic g;
  geod_init(&g, CONST_A, CONST_F);
  geod_inverse(&g, lat1, lon1, lat2, lon2, &D, 0, 0);
  return D;
}

node_t **node_from_id(node_t *nodes[], u64 size, nid_t id){
  
  node_t balls = {.id = id};
  node_t *bp = &balls;
  node_t **foundNode = bsearch(&bp, nodes, size, sizeof(nodes[0]), compareNodes);
  if (foundNode == NULL) fprintf(stderr, "Could not find node with ID: %lu\n", id); // Debug, should never occur unless a incomplete road is loaded in.
  return foundNode;
}

double find_length(node_t *nodes[], u64 size, road_t* road){
  double distance = 0;
  for(uint i = 1; i < road->nodeAmount; ++i){
    node_t **tmp1 = node_from_id(nodes, size, road->nodeIds[i-1]);
    node_t **tmp2 = node_from_id(nodes, size, road->nodeIds[i]);
    if(tmp1 != NULL && tmp2 != NULL)
      distance += node_distance(**tmp1, **tmp2);
  }
  return distance;
}

double total_length(road_t *roads[], u64 size){
  double length = 0;
  for(u64 i = 0; i < size; ++i){
    length += roads[i]->length;
  }
  return length;
}

void split_roads(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 *roads_size) {
  for (u64 i = 0; i < *roads_size; i++) {

    // create a new road from each consecutive node pair
    for (u64 j = roads[i]->nodeAmount-1; j > 0; j--) {

      // break if road already only has 2 or less nodes, no need to split
      if (roads[i]->nodeAmount <= 2)
        break;

      // assign start and end nodes for new road segment
      node_t *start_node = *node_from_id(nodes, nodes_size, roads[i]->nodeIds[j-1]);
      node_t *end_node = *node_from_id(nodes, nodes_size, roads[i]->nodeIds[j]);

      // create new road
      u64 new_index = *roads_size;
      nid_t new_id = roads[*roads_size-1]->id + 1;
      roads[new_index]->id = new_id;
      roads[new_index]->nodeAmount = 2;
      roads[new_index]->nodeIds[0] = start_node->id;
      roads[new_index]->nodeIds[1] = end_node->id;
      roads[new_index]->prio = roads[i]->prio;
      (*roads_size)++;

      u64 old_index;

      // remove end_node id from old road
      old_index = 0;
      while (end_node->id != roads[i]->nodeIds[old_index]) old_index++;
      // shift all elements to the right one position left
      for (int k = old_index; k < roads[i]->nodeAmount-1; k++) {
        roads[i]->nodeIds[k] = roads[i]->nodeIds[k+1];
      }
      roads[i]->nodeAmount--;

      // remove connection to old road from end_node
      old_index = 0;
      // find index of old road
      while (end_node->connects[old_index]->id != roads[i]->id) old_index++;
      // shift all elements to the right one position left
      for (int k = old_index; k < end_node->amountOfConnects-1; k++) {
        end_node->connects[k] = end_node->connects[k+1];
      }
      end_node->amountOfConnects--;

      // add the new road to both of its nodes, was missing, so connects broke
      end_node->connects[end_node->amountOfConnects++] = roads[new_index];
      start_node->connects[start_node->amountOfConnects++] = roads[new_index];
    }
  }
}
