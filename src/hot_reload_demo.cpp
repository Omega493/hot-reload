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

#ifdef _WIN32
  #include <Windows.h>
#else // ^^^ _WIN32 || !_WIN32 vvv
  #include <fcntl.h>
  #include <unistd.h>
  #include <dlfcn.h>
  #include <sys/stat.h>
#endif // _WIN32

#include <iostream>
#include <cstdio>

int main() {
  std::cout << "Started!\n\nInput: " << std::flush;

  double a, b;
  char op;

#ifdef _WIN32
  const char* const lib_path{ "calc.dll" };
#else // ^^^ _WIN32 || !_WIN32 vvv
  const char* const lib_path{ "./libcalc.so" };
#endif // _WIN32

  while (std::scanf("%lf%c%lf", &a, &op, &b) == 3) {

#ifdef _WIN32
    HMODULE calc_module{ LoadLibraryA(lib_path) };
#else // ^^^ WIN32 || !_WIN32 vvv
    void* const calc_module{ dlopen(lib_path, RTLD_LAZY) };
#endif // _WIN32

    if (calc_module) {
      const char* const func_name{ "choose_func" };
      typedef double (*choose_func_ptr)(double, double, char); // Function pointer

#ifdef _WIN32
      // Every new iteration of the loop creates a new link to the DLL
      // The following loads the DLL, specifically, the function within the DLL
      const choose_func_ptr math_op{ (choose_func_ptr)GetProcAddress(calc_module, func_name) };

      if (math_op) std::cout << "Result: " << math_op(a, b, op) << "\n\nNext: " << std::flush;
      else std::cerr << "Error: " << func_name << " not found in DLL.\n\nNext: " << std::flush;

      (void)FreeLibrary(calc_module); // Severs the link to the DLL
#else // ^^^ _WIN32 || !_WIN32 vvv
      // Every new iteration of the loop creates a new link to the shared object
      // The following loads the so, specifically, the function within the so
      const choose_func_ptr math_op{ (choose_func_ptr)dlsym(calc_module, func_name) };
      const char* const dlsym_err{ dlerror() };

      if (dlsym_err) std::cerr << "Error loading symbol: " << dlsym_err << "\n\nNext: " << std::flush;
      else std::cout << "Result: " << math_op(a, b, op) << "\n\nNext: " << std::flush;

      (void)dlclose(calc_module); // Severs the link to the so
#endif // _WIN32
    }
#ifdef _WIN32
    else std::cerr << "Failed to load DLL.\n\nNext: ";
#else // ^^^ _WIN32 || !_WIN32 vvv
    else std::cerr << "Failed to load shared object.\n\nNext: ";
#endif // _WIN32
  }

  return 0;
}
