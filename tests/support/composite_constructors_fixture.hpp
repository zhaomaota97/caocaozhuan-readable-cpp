#pragma once

#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace composite_constructors_test_support {

constexpr std::size_t kObjectSize = 0x2400U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::uint32_t flags;
};

struct Context {
  Buffer* object = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1);
    const auto third = line.find('\t', second + 1);
    vectors.push_back({line.substr(0, first),
                       parse_hex(line.substr(first + 1,
                                             second - first - 1)),
                       third == std::string::npos
                           ? line.substr(second + 1)
                           : line.substr(second + 1, third - second - 1),
                       third == std::string::npos
                           ? 0U
                           : parse_hex(line.substr(third + 1))});
  }
  return vectors;
}

inline std::uint32_t offset_of(const void* pointer) {
  const auto numeric = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(context().object->data());
  return static_cast<std::uint32_t>(numeric - base);
}

inline void __fastcall trace_subobject(void* object) noexcept {
  context().trace += "small=" + hex32(offset_of(object)) + ";";
}

inline void __fastcall trace_windows(void* object) noexcept {
  context().trace += "windows=" + hex32(offset_of(object)) + ";";
}

inline void __fastcall trace_vtable(void* object) noexcept {
  context().trace += "base=" + hex32(offset_of(object)) + ";";
}

inline std::uint32_t __fastcall trace_base(
    void* object, void*) noexcept {
  context().trace += "base=" + hex32(offset_of(object)) + ";";
  return 0;
}

inline std::uint32_t __fastcall trace_cleanup(
    void* object, void*) noexcept {
  context().trace += "cleanup=" + hex32(offset_of(object)) + ";";
  return 0;
}

inline void __cdecl trace_free(std::uint32_t object) noexcept {
  const auto address = static_cast<std::uintptr_t>(object);
  const auto base = reinterpret_cast<std::uintptr_t>(context().object->data());
  context().trace += "free=" + hex32(static_cast<std::uint32_t>(
      address - base)) + ";";
}

inline std::string encode(const Buffer& object) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : object) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  Buffer object{};
  auto& current = context();
  current.object = &object;
  current.trace.clear();
  if (vector.seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(vector.seed)));
  }
  caocao::native::set_native_object_count_4b68c8(0);

  void* returned = nullptr;
  switch (vector.operation) {
    case 0x00472960U:
      returned = caocao::native::construct_text_window_472960(
          object.data(), nullptr);
      break;
    case 0x00472A50U:
      returned = caocao::native::construct_text_layout_composite_472a50(
          object.data(), nullptr);
      break;
    case 0x00472AB0U:
      returned = caocao::native::construct_layout_render_composite_472ab0(
          object.data(), nullptr);
      break;
    case 0x00472CB0U:
      returned = caocao::native::construct_nested_text_layout_472cb0(
          object.data(), nullptr);
      break;
    case 0x00472F50U:
      returned = caocao::native::construct_render_table_472f50(
          object.data(), nullptr);
      break;
    case 0x00472B80U: {
      auto& lifecycle = caocao::native::native_object_lifecycle_dependencies();
      auto& draw = caocao::native::draw_state_wrapper_dependencies();
      const auto previous_windows = lifecycle.destroy_windows_object_475790;
      const auto previous_cleanup = draw.cleanup_46e377;
      lifecycle.destroy_windows_object_475790 = &trace_windows;
      draw.cleanup_46e377 = &trace_cleanup;
      caocao::native::destroy_layout_windows_472b80(object.data(), nullptr);
      lifecycle.destroy_windows_object_475790 = previous_windows;
      draw.cleanup_46e377 = previous_cleanup;
      break;
    }
    case 0x0043E3A0U: {
      auto& lifecycle = caocao::native::native_object_lifecycle_dependencies();
      auto& draw = caocao::native::draw_state_wrapper_dependencies();
      const auto previous_windows = lifecycle.destroy_windows_object_475790;
      const auto previous_cleanup = draw.cleanup_46e377;
      lifecycle.destroy_windows_object_475790 = &trace_windows;
      draw.cleanup_46e377 = &trace_cleanup;
      caocao::native::destroy_composite_subobjects_43e3a0(
          object.data(), nullptr);
      lifecycle.destroy_windows_object_475790 = previous_windows;
      draw.cleanup_46e377 = previous_cleanup;
      break;
    }
    case 0x0045F6B0U:
      returned = caocao::native::initialize_text_composite_5f6b0(object.data());
      break;
    case 0x0045F720U: {
      auto& draw = caocao::native::draw_state_wrapper_dependencies();
      const auto previous_cleanup = draw.cleanup_46e377;
      draw.cleanup_46e377 = &trace_cleanup;
      caocao::native::destroy_text_composite_5f720(object.data());
      draw.cleanup_46e377 = previous_cleanup;
      break;
    }
    case 0x00472DE0U: {
      auto& lifecycle = caocao::native::native_object_lifecycle_dependencies();
      const auto previous_subobject = lifecycle.destroy_subobject_40e1f0;
      const auto previous_windows = lifecycle.destroy_windows_object_475790;
      const auto previous_vtable = lifecycle.destroy_vtable_object_475830;
      lifecycle.destroy_subobject_40e1f0 = &trace_subobject;
      lifecycle.destroy_windows_object_475790 = &trace_windows;
      lifecycle.destroy_vtable_object_475830 = &trace_vtable;
      caocao::native::destroy_nested_text_layout_472de0(
          object.data(), nullptr);
      lifecycle.destroy_subobject_40e1f0 = previous_subobject;
      lifecycle.destroy_windows_object_475790 = previous_windows;
      lifecycle.destroy_vtable_object_475830 = previous_vtable;
      break;
    }
    case 0x004726A0U:
    case 0x00472600U:
    case 0x004726D0U:
    case 0x00472750U: {
      auto& lifecycle = caocao::native::native_object_lifecycle_dependencies();
      const auto previous_subobject = lifecycle.destroy_subobject_40e1f0;
      const auto previous_windows = lifecycle.destroy_windows_object_475790;
      lifecycle.destroy_subobject_40e1f0 = &trace_subobject;
      lifecycle.destroy_windows_object_475790 = &trace_windows;
      if (vector.operation == 0x004726A0U) {
        caocao::native::destroy_window_image_range_4726a0(
            object.data(), nullptr);
      } else if (vector.operation == 0x00472600U) {
        caocao::native::destroy_window_image_roots_472600(
            object.data(), nullptr);
      } else if (vector.operation == 0x004726D0U) {
        caocao::native::destroy_nested_windows_4726d0(
            object.data(), nullptr);
      } else {
        caocao::native::destroy_nested_subobjects_472750(
            object.data(), nullptr);
      }
      lifecycle.destroy_subobject_40e1f0 = previous_subobject;
      lifecycle.destroy_windows_object_475790 = previous_windows;
      break;
    }
    case 0x00473110U: {
      auto& lifecycle = caocao::native::native_object_lifecycle_dependencies();
      auto& draw = caocao::native::draw_state_wrapper_dependencies();
      const auto previous_cleanup = draw.cleanup_46e377;
      const auto previous_free = lifecycle.free_heap_block_481020;
      draw.cleanup_46e377 = &trace_cleanup;
      lifecycle.free_heap_block_481020 = &trace_free;
      returned = caocao::native::destroy_draw_state_473110(
          object.data(), nullptr, vector.flags);
      draw.cleanup_46e377 = previous_cleanup;
      lifecycle.free_heap_block_481020 = previous_free;
      break;
    }
    case 0x004728C0U:
      returned = caocao::native::construct_nested_window_4728c0(
          object.data(), nullptr);
      break;
    case 0x004729C0U: {
      auto& lifecycle = caocao::native::native_object_lifecycle_dependencies();
      auto& passthrough =
          caocao::native::small_passthrough_wrapper_dependencies();
      const auto previous_subobject = lifecycle.destroy_subobject_40e1f0;
      const auto previous_base = passthrough.call_40e460;
      lifecycle.destroy_subobject_40e1f0 = &trace_subobject;
      passthrough.call_40e460 = &trace_base;
      caocao::native::destroy_window_base_4729c0(object.data(), nullptr);
      lifecycle.destroy_subobject_40e1f0 = previous_subobject;
      passthrough.call_40e460 = previous_base;
      break;
    }
    default:
      current.object = nullptr;
      return {};
  }

  const auto count = caocao::native::global_object_count_4b68c8();
  const auto is_destructor = vector.operation == 0x00472B80U ||
                             vector.operation == 0x0043E3A0U ||
                             vector.operation == 0x0045F720U ||
                             vector.operation == 0x00472DE0U ||
                             vector.operation == 0x004726A0U ||
                             vector.operation == 0x00472600U ||
                             vector.operation == 0x004726D0U ||
                             vector.operation == 0x00472750U ||
                             vector.operation == 0x004729C0U;
  const auto row = "name=" + vector.name + " count=" + hex32(count) +
         " result=" + (is_destructor ? "void" :
                       (returned == object.data() ? "object" : "other")) +
         " object=" + encode(object) + " events=" + current.trace;
  current.object = nullptr;
  return row;
}

}  // namespace composite_constructors_test_support
