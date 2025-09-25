cmake_minimum_required(VERSION 3.20)

project(hlcgif)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cgif.hdll
    gif.cpp
    libs/cgif/src/cgif.c
    libs/cgif/src/cgif_raw.c
)
target_include_directories(cgif.hdll PRIVATE libs/cgif/inc)

set_target_properties(cgif.hdll PROPERTIES PREFIX "" OUTPUT_NAME cgif SUFFIX .hdll)

IF(WIN32)
    IF(BUILD_HASHLINK)
		IF (NOT TARGET libhl)
            add_subdirectory(${HL_LIBS_DIR}/hashlink hashlink)
            set_property(TARGET libhl PROPERTY POSITION_INDEPENDENT_CODE ON)
		ENDIF()
		target_link_libraries(cgif.hdll libhl)
	ELSE()
        target_include_directories(cgif.hdll PUBLIC $ENV{HASHLINKPATH}/include)
        target_link_libraries(cgif.hdll $ENV{HASHLINKPATH}/libhl.lib)
    ENDIF()
ELSEIF(APPLE)
    IF(BUILD_HASHLINK)
		IF (NOT TARGET libhl)
            add_subdirectory(${HL_LIBS_DIR}/hashlink hashlink)
            set_property(TARGET libhl PROPERTY POSITION_INDEPENDENT_CODE ON)
		ENDIF()
		target_link_libraries(cgif.hdll libhl)
	ELSE()
        target_include_directories(cgif.hdll PUBLIC ${HLPATH}/include)
        target_link_libraries(cgif.hdll ${HLPATH}/lib/libhl.dylib)
    ENDIF()

    if (NOT IOS)
        find_library(APPLICATION_SERVICES_FRAMEWORK ApplicationServices REQUIRED)
        target_link_libraries(cgif.hdll ${APPLICATION_SERVICES_FRAMEWORK})
    endif()
ELSE()
    IF(BUILD_HASHLINK)
        IF (NOT TARGET libhl)
            add_subdirectory(${HL_LIBS_DIR}/hashlink hashlink)
            set_property(TARGET libhl PROPERTY POSITION_INDEPENDENT_CODE ON)
        ENDIF()
        target_link_libraries(cgif.hdll libhl)
    ELSE()
        target_include_directories(cgif.hdll PUBLIC $ENV{HASHLINKPATH}/src)
        target_link_libraries(cgif.hdll $ENV{HASHLINKPATH}/libhl.so)
    ENDIF()
ENDIF()

install(TARGETS cgif.hdll DESTINATION lib)