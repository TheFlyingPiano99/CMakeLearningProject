function(print_path_variables)
	message(STATUS "CMAKE_SOURCE_DIR = ${CMAKE_SOURCE_DIR}")			# Always the directory where the top-level CMakeLists.txt is located
	message(STATUS "CMAKE_BINARY_DIR = ${CMAKE_BINARY_DIR}")			# Always the directory where the binary files are located for the top-level source dir
	message(STATUS "PROJECT_SOURCE_DIR = ${PROJECT_SOURCE_DIR}")		# The directory where the CMakeLists.txt of the last project() command is located
	message(STATUS "PROJECT_BINARY_DIR = ${PROJECT_BINARY_DIR}")		# The directory where the binaries associated with the CMakeLists.txt of the last project() command are located
	message(STATUS "CMAKE_CURRENT_SOURCE_DIR = ${CMAKE_CURRENT_SOURCE_DIR}")	# The directory where the currently processed CMakeLists.txt is located only overwritten by add_subdirectory()
	message(STATUS "CMAKE_CURRENT_BINARY_DIR = ${CMAKE_CURRENT_BINARY_DIR}")	# The directory where the binaries associated with the currently processed CMakeLists.txt are located
	message(STATUS "CMAKE_CURRENT_LIST_FILE = ${CMAKE_CURRENT_LIST_FILE}")		# Currently processed CMake script file
	message(STATUS "CMAKE_CURRENT_LIST_DIR = ${CMAKE_CURRENT_LIST_DIR}")		# The directory of the currently processed CMake script file
endfunction()

print_path_variables()