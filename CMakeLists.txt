cmake_minimum_required(VERSION 3.21)

project(nsh)

set(CMAKE_CXX_STANDARD 17)

add_executable(nsh
	main.cpp
	parser.cpp
	executer.cpp
	builtins.cpp

)
