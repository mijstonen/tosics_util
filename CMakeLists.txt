cmake_minimum_required(VERSION 3.5)
#############
project(util)
#############

# intellegence support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#____________________________________________________________________________________
# define

set(PRJ_PARENT "/home/michel/Projects/Kdevelop")
 set(INCLUDE_PATH "${PRJ_PARENT}/util/")
set(CMAKE_CXX_COMPILER /usr/bin/g++)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ")
# optimization options -00 -0g -01 with good..ok debuggablility
set(CMAKE_CXX_FLAGS_DEBUG "-DDEBUG=1 -O1 -ggdb")

# report actual header file inclusions
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-H)
endif()

# to link with libtrace ?  link_directories(/usr/local/lib)  or use find_package??? and find_library???

add_definitions(
)

add_compile_options(
    -march=native
    -save-temps
    -std=gnu++26
    -fcoroutines
    -fconcepts
    -ggdb
    -I${INCLUDE_PATH}
    -include stdinc.hpp
 # next -Wconversion -Wsign-conversion
    -Wall -Wextra -Wold-style-cast -Werror
    -x c++
    )
#____________________________________________________________________________________
# compile

add_library(
    util STATIC
    util.cpp
)

add_executable(
    demos
    util_demos.cpp
)

#____________________________________________________________________________________
# link

target_link_libraries(demos
  util
  stdc++fs
  pthread
  dl
  atomic
  stdc++exp
)

#____________________________________________________________________________________
# test

enable_testing()

add_test(demos
  demos
)

#____________________________________________________________________________________
# install

# install(TARGETS demos RUNTIME DESTINATION bin)

