cmake_minimum_required(VERSION 3.24)

project(caocaozhuan_readable_cpp VERSION 0.1.0 LANGUAGES CXX)

add_library(caocao_core
  src/native/exact_helpers.cpp
  src/native/game_globals.cpp
  src/native/game_record.cpp
  src/native/scalar_fields.cpp
  src/native/trivial_calls.cpp
  src/native/text_layout_cursor.cpp
  src/native/window_placement.cpp
)

target_include_directories(caocao_core PUBLIC include)
target_compile_features(caocao_core PUBLIC cxx_std_20)

if(MSVC)
  target_compile_options(caocao_core PRIVATE /W4 /WX /permissive-)
else()
  target_compile_options(caocao_core PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

include(CTest)
if(BUILD_TESTING)
  find_package(Python3 COMPONENTS Interpreter QUIET)
  if(Python3_Interpreter_FOUND)
    add_test(NAME reference_corpus
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/verify_reference_corpus.py --check)
    add_test(NAME inferred_return_signatures
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/infer_void_return_overrides.py --check)
    add_test(NAME mechanical_draft
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/mechanical_draft_test.py)
    add_test(NAME native_pe
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/native_pe_test.py)
  endif()

  add_executable(window_placement_test tests/window_placement_test.cpp)
  target_link_libraries(window_placement_test PRIVATE caocao_core)
  add_test(NAME window_placement COMMAND window_placement_test)

  add_executable(text_layout_cursor_test tests/text_layout_cursor_test.cpp)
  target_link_libraries(text_layout_cursor_test PRIVATE caocao_core)
  add_test(NAME text_layout_cursor COMMAND text_layout_cursor_test)

  add_executable(text_layout_cursor_probe
    tests/support/text_layout_cursor_probe.cpp)
  target_link_libraries(text_layout_cursor_probe PRIVATE caocao_core)

  add_executable(game_record_test tests/game_record_test.cpp)
  target_link_libraries(game_record_test PRIVATE caocao_core)
  add_test(NAME game_record COMMAND game_record_test)

  add_executable(game_record_probe tests/support/game_record_probe.cpp)
  target_link_libraries(game_record_probe PRIVATE caocao_core)

  add_executable(trivial_calls_probe tests/support/trivial_calls_probe.cpp)
  target_link_libraries(trivial_calls_probe PRIVATE caocao_core)

  add_executable(exact_helpers_test tests/exact_helpers_test.cpp)
  target_link_libraries(exact_helpers_test PRIVATE caocao_core)
  add_test(NAME exact_helpers COMMAND exact_helpers_test)

  add_executable(scalar_fields_test tests/scalar_fields_test.cpp)
  target_link_libraries(scalar_fields_test PRIVATE caocao_core)
  add_test(NAME scalar_fields COMMAND scalar_fields_test)
endif()
