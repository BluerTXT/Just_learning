cmake_minimum_required (VERSION 3.10)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("FileManipulationExample")

add_executable (FileManipulationExample "${CMAKE_CURRENT_SOURCE_DIR}/src/FileManipulationExample.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/headers/FileManipulationExample.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET FileManipulationExample PROPERTY CXX_STANDARD 20)
endif()

target_compile_options(FileManipulationExample PRIVATE /utf-8)