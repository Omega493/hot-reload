/*
 * Copyright (C) 2026 Omega493

 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef LOGIC_CALC_H
#define LOGIC_CALC_H

#ifdef _WIN32
  #ifdef CALC_EXPORTS
    #define CALC_API extern "C" __declspec(dllexport)
  #else // ^^^ dllexport || dllimport vvv
    #define CALC_API extern "C" __declspec(dllimport)
  #endif
#else // ^^^ _WIN32 || !_WIN32 vvv
  #define CALC_API extern "C" __attribute__((visibility("default")))
#endif // _WIN32

CALC_API double choose_func(const double x, const double y, const char op);

#endif // LOGIC_CALC_H
