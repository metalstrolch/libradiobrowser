cmake_minimum_required(VERSION 4.0)

# Create a library called "libvtuner".
project (LIBRADIOBROWSER VERSION 1.0 LANGUAGES CXX)

include(GNUInstallDirs)

find_package(LibXml2 REQUIRED)
#include_directories(${LIBXML2_INCLUDE_DIR})
find_package(CURL REQUIRED)
#include_directories(${LIBCURL_INCLUDE_DIR})

#add a compile target for our shared library
add_library (radiobrowser getinmemory.cpp libradiobrowser.cpp xmlparser.cpp include/libradiobrowser.h radiobrowseritem.h radiobrowseritem.cpp)

# Add the current directory to include directories
target_include_directories (radiobrowser PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
# Add the include directory to include directories
target_include_directories (radiobrowser PUBLIC 
	$<BUILD_INTERFACE:${LIBRADIOBROWSER_SOURCE_DIR}/include/> 
	$<INSTALL_INTERFACE:include/>
)

target_link_libraries(radiobrowser PUBLIC CURL::libcurl)
target_link_libraries(radiobrowser PUBLIC LibXml2::LibXml2)

#install library and cmake exports for others to find them
INSTALL(
	TARGETS radiobrowser
	EXPORT libradiobrowserConfig #export for others to include
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR} #static if any goes to
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR} #shared if any goes to
	RUNTIME DESTINATION bin #windows location for binary
	INCLUDES DESTINATION include
)

#install header files as well
INSTALL (FILES ${LIBRADIOBROWSER_SOURCE_DIR}/include/libradiobrowser.h DESTINATION include)

# This makes the project importable from the install directory
# Put config file in per-project dir (name MUST match), can also
# just go into <prefix>/cmake.
install(EXPORT libradiobrowserConfig DESTINATION share/libradiobrowser/cmake)

# This makes the project importable from the build directory
export(TARGETS radiobrowser FILE libradiobrowserConfig.cmake)

add_executable (main main.cpp)
target_link_libraries(main radiobrowser)
