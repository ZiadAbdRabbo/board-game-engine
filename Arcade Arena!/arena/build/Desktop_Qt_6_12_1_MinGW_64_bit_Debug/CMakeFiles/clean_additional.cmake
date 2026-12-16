# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "ArcadeHubQt_autogen"
  "CMakeFiles\\ArcadeHubQt_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ArcadeHubQt_autogen.dir\\ParseCache.txt"
  )
endif()
