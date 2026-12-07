# Build Windows (MinGW) du projet depuis Linux, a lancer avec Wine (cf run.sh).
# Remplace SolutionGenerator.exe : memes projets et dependances que config/settings.json.
cmake_minimum_required(VERSION 3.20)
project(EventBusEx CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # pour clangd
set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_INCLUDES OFF) # -I en clair dans compile_commands.json

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif()

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../src)
set(RES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../res)
set(THIRD_PARTY ${CMAKE_CURRENT_SOURCE_DIR}/third_party)

# Dependances telechargees une seule fois dans linux/third_party
function(fetch_archive name url sha256)
	if(EXISTS ${THIRD_PARTY}/${name})
		return()
	endif()
	set(archive ${THIRD_PARTY}/${name}.tar.gz)
	message(STATUS "Telechargement de ${name}")
	file(DOWNLOAD ${url} ${archive} EXPECTED_HASH SHA256=${sha256} STATUS status)
	list(GET status 0 code)
	if(NOT code EQUAL 0)
		file(REMOVE ${archive})
		message(FATAL_ERROR "Echec du telechargement de ${url} : ${status}")
	endif()
	file(ARCHIVE_EXTRACT INPUT ${archive} DESTINATION ${THIRD_PARTY})
	file(REMOVE ${archive})
endfunction()

fetch_archive(DirectXMath-apr2025
	https://github.com/microsoft/DirectXMath/archive/refs/tags/apr2025.tar.gz
	8ac7f060d7fcc971d77c5a9f3ff98548ecf119c144a7c2dd9d21f4b66ba94cd4)

# MinGW ne fournit pas de lib d'import pour wmvcore (lecture MP3 du cpu-engine)
set(WMVCORE_LIB ${CMAKE_CURRENT_BINARY_DIR}/libwmvcore.a)
add_custom_command(OUTPUT ${WMVCORE_LIB}
	COMMAND x86_64-w64-mingw32-dlltool -d ${CMAKE_CURRENT_SOURCE_DIR}/wmvcore.def -l ${WMVCORE_LIB}
	DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/wmvcore.def)
add_custom_target(wmvcore-implib DEPENDS ${WMVCORE_LIB})

add_library(directxmath INTERFACE)
target_include_directories(directxmath INTERFACE ${THIRD_PARTY}/DirectXMath-apr2025/Inc)

# Un projet = un dossier de src/, comme avec SolutionGenerator
function(add_project name type)
	cmake_parse_arguments(P "PCH" "" "DEPS;LIBS" ${ARGN})
	file(GLOB_RECURSE sources CONFIGURE_DEPENDS ${SRC_DIR}/${name}/*.cpp)
	if(NOT sources)
		message(WARNING "src/${name} ne contient aucun .cpp : projet ${name} ignore")
		return()
	endif()
	if(type STREQUAL "LIB")
		add_library(${name} STATIC ${sources})
	elseif(type STREQUAL "WINDOW")
		add_executable(${name} WIN32 ${sources})
	else()
		add_executable(${name} ${sources})
	endif()
	target_include_directories(${name} PUBLIC ${SRC_DIR}/${name} ${SRC_DIR})
	target_include_directories(${name} SYSTEM PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/compat)
	target_compile_options(${name} PRIVATE "SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/compat/mingw-compat.h")
	target_link_libraries(${name} PUBLIC ${P_DEPS} ${P_LIBS})
	if(P_PCH)
		target_precompile_headers(${name} PRIVATE ${SRC_DIR}/${name}/pch.h)
	endif()
	if(NOT type STREQUAL "LIB")
		target_link_options(${name} PRIVATE -static)
	endif()
endfunction()

# cpu-engine
add_project(cpu-core LIB PCH LIBS directxmath)
target_compile_options(cpu-core PUBLIC -msse4.1)
# Comme les configs VS : _DEBUG en Debug (crtdbg.h factice dans compat), NDEBUG sinon
target_compile_definitions(cpu-core PUBLIC $<IF:$<CONFIG:Debug>,_DEBUG,NDEBUG>)
add_dependencies(cpu-core wmvcore-implib)
target_link_libraries(cpu-core PUBLIC
	winmm ws2_32 xinput xaudio2_9 msacm32 ${WMVCORE_LIB} d2d1 ole32 gdi32 user32 uuid)
add_project(cpu-render LIB PCH DEPS cpu-core)
add_project(cpu-engine LIB PCH DEPS cpu-render)
add_project(EventBusEx WINDOW DEPS cpu-engine)
