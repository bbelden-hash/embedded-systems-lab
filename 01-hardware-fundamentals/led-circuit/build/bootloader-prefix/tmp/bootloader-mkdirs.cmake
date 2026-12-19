# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/bbbelden/esp/esp-idf/components/bootloader/subproject"
  "/home/bbbelden/Desktop/embedded-systems-lab/01-hardware-fundamentals/led-circuit/build/bootloader"
  "/home/bbbelden/Desktop/embedded-systems-lab/01-hardware-fundamentals/led-circuit/build/bootloader-prefix"
  "/home/bbbelden/Desktop/embedded-systems-lab/01-hardware-fundamentals/led-circuit/build/bootloader-prefix/tmp"
  "/home/bbbelden/Desktop/embedded-systems-lab/01-hardware-fundamentals/led-circuit/build/bootloader-prefix/src/bootloader-stamp"
  "/home/bbbelden/Desktop/embedded-systems-lab/01-hardware-fundamentals/led-circuit/build/bootloader-prefix/src"
  "/home/bbbelden/Desktop/embedded-systems-lab/01-hardware-fundamentals/led-circuit/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/bbbelden/Desktop/embedded-systems-lab/01-hardware-fundamentals/led-circuit/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/bbbelden/Desktop/embedded-systems-lab/01-hardware-fundamentals/led-circuit/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
