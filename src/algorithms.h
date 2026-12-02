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

#include "osmlib.h"

/*
 * Returns wether the subset_roads array is a subset of the roads array.
 * 1 if it is a subset.
 * 0 if it is not a subset.
 *
 * @param[in] *road_t[] road_t-array of pre-malloc'ed pointers to roads
 * @param[in] u64 size of the subset_roads-array.
 * @param[in] *road_t[] road_t-array of pre-malloc'ed pointers to roads.
 * @param[in] u64 size of the roads-array.
 * @return int wether subset_roads is a subset of roads.
 */
int is_subset_roads(road_t *subset_roads[], u64 subset_size, road_t *roads[], u64 size);

