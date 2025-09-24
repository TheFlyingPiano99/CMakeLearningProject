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

set_property(GLOBAL 
	PROPERTY MY_PROPERTY
	1
	2
	3
	4
)

get_property(my_var GLOBAL PROPERTY MY_PROPERTY)	# Get the value of a property
message(STATUS "MY_PROPERTY has the value = ${my_var}")	# Print the value of a property

if(my_var)
	message(STATUS "Entered if-statement.")
else()
	message(STATUS "Didn't enter if-statement.")
endif()

set(my_var2 "item1" "item2" "${PROJECT_SOURCE_DIR}")

message(STATUS my_var2)			# Passed as a string literal
message(STATUS "my_var2")		# Passed as a string literal
message(STATUS "${my_var2}")	# Passed as a list (separated by ";")
message(STATUS ${my_var2})		# Exapanded into separate arguments

function(print_args)
	message(STATUS "Printing function arguments:")
	foreach(arg IN LISTS ARGN)
		message(STATUS "Arg: ${arg}")
	endforeach()
endfunction()

print_args(${my_var2})

target_compile_definitions(${PROJECT_NAME}
	PRIVATE
	MY_MACRO=1
)								# Define a macro for this target

include(cmakeScripts/PathVariables.cmake)	# Include a cmake script
print_path_variables()			# Call a function from the included script