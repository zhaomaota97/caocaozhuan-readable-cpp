#pragma once

#include <scene_resource_refresh_fixture.hpp>

namespace scene_resource_refresh_test_support {

inline std::string run(const Vector& vector) {
  resource_word = vector.resource_word;
  source_pointer = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(vector.source_pointer));
  compared_word = vector.compared_word;
  trace.clear();
  active_vector = &vector;

  reset_scene_resource_refresh_dependencies();
  auto& hooks = scene_resource_refresh_dependencies();
  hooks.retain_frame = &retain_frame;
  hooks.unload_resource = &unload_resource;
  hooks.load_resource = &load_resource;
  hooks.query_status = &query_status;
  hooks.select_menu = &select_menu;
  hooks.release_frame = &release_frame;
  hooks.resource_word = &resource_word;
  hooks.source_pointer = &source_pointer;
  hooks.compared_resource_word = &compared_word;
  hooks.resource = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x004b6028U));

  refresh_scene_resource();
  reset_scene_resource_refresh_dependencies();
  const std::string observed_trace = trace;
  active_vector = nullptr;
  std::string output = vector.name;
  output.push_back(' ');
  output += "word=";
  output += hex4(resource_word);
  output.push_back(' ');
  output += "trace=";
  output += observed_trace;
  output.push_back(' ');
  output += "resource=004B6028";
  return output;
}

}  // namespace scene_resource_refresh_test_support
