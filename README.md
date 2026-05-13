# Murata 1SJ LoRa Module BSP for STM32L072

This repository contains a Board Support Package (BSP) for the Murata 1SJ LoRa module (LBAA0QB1SJ) running on STM32L072-based designs.

## Repository Structure

- `Inc/` - Header files for the BSP components and module-specific interfaces.
- `Src/` - Source files implementing board initialization, peripheral setup, and driver glue for the module.
- `CMakeLists.txt` - CMake build setup for adding this BSP as a library or dependency.
- `README.md` - This documentation file.

## Using the BSP with CMake

### Clone the Repository

Open a terminal and clone this repository into your project workspace:

```sh
git clone https://github.com/<your-org>/BSP-Dev-LM14.git
```

### Add the BSP as a Subdirectory

In your application `CMakeLists.txt`, include the BSP repository as a subdirectory:

```cmake
add_subdirectory("${CMAKE_SOURCE_DIR}/Drivers/BSP/1SJ")
```

### Link the STM32CubeMX Dependency

Link the stm32cubemx CMake Library to allow the BSP access to core includes and stm32 libraries

```cmake
target_link_libraries(1SJ_Driver PRIVATE stm32cubemx)
```

### Link the BSP Library

Link the BSP to your existing CMake Project

```cmake
target_link_libraries(my_app PRIVATE 1SJ_Driver)
```

If the BSP target name differs, adjust it to match the library target defined in `Drivers/BSP/1SJ/CMakeLists.txt`.


### Test the library linking

After linking the 1SJ_Driver library to your project you should be able to access it's resources.

```c
#include "1sj.h"
const uint32_t version = BSP_GetVersion();
```

## Notes

- This BSP is designed for the Murata 1SJ LoRa module on LBAA0QB1SJ-295 hardware.
- Update the CMake target names as needed to match the actual project layout.
