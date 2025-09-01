add_library(mylib "src/mylib.cpp")					# Create the cmake-target for this library

target_include_directories(mylib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include) # The content of the include dir of this library will be also available in the project for including