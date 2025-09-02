cmake_minimum_required(VERSION 3.10 FATAL_ERROR)
project(myproject)						# Define project name

set(CMAKE_CXX_STANDARD 23)				# Define Cpp standard
set(CMAKE_CXX_STANDARD_REQUIRED YES)	# Force standard
set(CMAKE_CXX_EXTENSIONS OFF)			# Disable extensions

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)	# Used when linking dynamic libs on Windows (.dll)

#--------------------------------------------------------------------



add_executable(${PROJECT_NAME}
		"src/main.cpp"
		"src/MyClass.cpp"
)													# Add all cpp files of this project (Not including the linked libs)

target_include_directories(${PROJECT_NAME}
		PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/include
)													# included headers will be searched for in these dirs

target_link_libraries(${PROJECT_NAME} PRIVATE mylib)		# The libraries associated with the listed cmake-targets will be linked

add_subdirectory(libs/mylib)						# Link to a subfolder containing a CMakeLists.txt file
