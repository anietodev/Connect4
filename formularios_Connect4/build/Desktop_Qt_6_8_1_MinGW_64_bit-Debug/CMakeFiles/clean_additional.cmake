# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\formularios_Connect4_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\formularios_Connect4_autogen.dir\\ParseCache.txt"
  "formularios_Connect4_autogen"
  )
endif()
