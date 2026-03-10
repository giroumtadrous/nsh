cmake_minimum_required(VERSION 3.21)

project(myproj)

set(CMAKE_CXX_STANDARD 17)

add_executable(myproj
	main.cpp
	parser.cpp
	executer.cpp
	builtins.cpp
)
