#pragma once

#include <caocao/native/dialog_session.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace caocao::test_support {

struct DialogSessionConstructorVector {
  std::string name;
  std::uint32_t failure_mask = 0;
};

struct DialogSessionConstructorResult {
  bool result_matches = false;
  bool render_arguments_match = false;
  std::string order;
  std::array<std::uint32_t, 4> holder_offsets{};
  std::array<std::uint32_t, 4> allocation_sizes{};
  std::array<std::uint8_t, 4> allocation_flags{};
  std::array<std::uint32_t, 4> error_texts{};
  std::array<std::uint32_t, 4> error_count{};
  std::uint32_t hash = 0;
  std::array<std::uint8_t, 0x300> object{};
};

struct DialogSessionLifecycleResult {
  bool result_matches = false;
  std::string order;
  std::uint32_t hash = 0;
  std::array<std::uint8_t, 0x300> object{};
};

struct DialogSessionOrderResult {
  bool called = false;
  std::uint32_t comparator = 0;
  std::uint32_t count = 0;
  std::uint32_t direction = 0;
  std::uint32_t context = 0;
  std::uint32_t bytes_offset = 0xffffffffU;
  std::uint32_t hash = 0;
  std::array<std::uint8_t, 0x300> object{};
};

inline std::uint32_t dialog_constructor_hash(
    const std::array<std::uint8_t, 0x300>& bytes) noexcept {
  std::uint32_t hash = 2166136261U;
  for (const auto byte : bytes) {
    hash ^= byte;
    hash *= 16777619U;
  }
  return hash;
}

inline std::string dialog_constructor_hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<DialogSessionConstructorVector>
load_dialog_session_constructor_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::vector<DialogSessionConstructorVector> vectors;
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find('\t');
    if (separator == std::string::npos) {
      throw std::runtime_error("malformed vector row: " + line);
    }
    DialogSessionConstructorVector vector;
    vector.name = line.substr(0, separator);
    vector.failure_mask = static_cast<std::uint32_t>(
        std::stoul(line.substr(separator + 1U), nullptr, 0));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string format_dialog_session_constructor_result(
    const DialogSessionConstructorVector& vector,
    const DialogSessionConstructorResult& result) {
  std::ostringstream stream;
  stream << "name=" << vector.name;
  stream << " result=" << (result.result_matches ? '1' : '0');
  stream << " render=" << (result.render_arguments_match ? '1' : '0');
  stream << " order=" << result.order;
  stream << " hash=" << dialog_constructor_hex8(result.hash);
  stream << " holders=";
  for (std::size_t index = 0; index < result.holder_offsets.size(); ++index) {
    if (index != 0) stream << ',';
    stream << dialog_constructor_hex8(result.holder_offsets[index]);
  }
  stream << " sizes=";
  for (std::size_t index = 0; index < result.allocation_sizes.size(); ++index) {
    if (index != 0) stream << ',';
    stream << dialog_constructor_hex8(result.allocation_sizes[index]);
  }
  stream << " flags=";
  for (std::size_t index = 0; index < result.allocation_flags.size(); ++index) {
    if (index != 0) stream << ',';
    stream << static_cast<std::uint32_t>(result.allocation_flags[index]);
  }
  stream << " errors=";
  for (std::size_t index = 0; index < result.error_texts.size(); ++index) {
    if (index != 0) stream << ',';
    stream << dialog_constructor_hex8(result.error_texts[index]) << ':'
           << result.error_count[index];
  }
  return stream.str();
}

inline std::string format_dialog_session_lifecycle_result(
    const std::string& name, const DialogSessionLifecycleResult& result) {
  std::ostringstream stream;
  stream << "name=" << name;
  stream << " result=" << (result.result_matches ? '1' : '0');
  stream << " order=" << result.order;
  stream << " hash=" << dialog_constructor_hex8(result.hash);
  return stream.str();
}

inline std::string format_dialog_session_order_result(
    const std::string& name, const DialogSessionOrderResult& result) {
  std::ostringstream stream;
  stream << "name=" << name;
  stream << " called=" << (result.called ? '1' : '0');
  stream << " compare=" << dialog_constructor_hex8(result.comparator);
  stream << " count=" << dialog_constructor_hex8(result.count);
  stream << " direction=" << dialog_constructor_hex8(result.direction);
  stream << " context=" << dialog_constructor_hex8(result.context);
  stream << " bytes=" << dialog_constructor_hex8(result.bytes_offset);
  stream << " hash=" << dialog_constructor_hex8(result.hash);
  return stream.str();
}

class DialogSessionConstructorHarness {
 public:
  explicit DialogSessionConstructorHarness(
      const DialogSessionConstructorVector& vector)
      : vector_(vector) {
    object_.fill(0xa5U);
    active_ = this;
  }

  ~DialogSessionConstructorHarness() {
    caocao::native::reset_dialog_session_constructor_dependencies();
    active_ = nullptr;
  }

  DialogSessionConstructorResult run() {
    auto& dependencies =
        caocao::native::dialog_session_constructor_dependencies();
    dependencies = {
        &initialize_object,
        &initialize_render_block,
        &allocate_holder,
        &report_allocation_error,
    };
    void* const result =
        caocao::native::construct_game_session_45be6d(object_.data());

    DialogSessionConstructorResult output;
    output.result_matches = result == object_.data();
    output.render_arguments_match = render_arguments_match_;
    output.order = order_;
    output.holder_offsets = holder_offsets_;
    output.allocation_sizes = allocation_sizes_;
    output.allocation_flags = allocation_flags_;
    output.error_texts = error_texts_;
    output.error_count = error_count_;
    output.hash = dialog_constructor_hash(object_);
    output.object = object_;
    return output;
  }

 private:
  std::uint32_t object_offset(const void* pointer) const noexcept {
    const auto* byte = static_cast<const std::uint8_t*>(pointer);
    if (byte < object_.data() ||
        byte >= object_.data() + static_cast<std::ptrdiff_t>(object_.size())) {
      return 0xffffffffU;
    }
    return static_cast<std::uint32_t>(byte - object_.data());
  }

  static void* __fastcall initialize_object(void* holder) noexcept {
    auto& self = *active_;
    self.order_ += 'o';
    self.order_ += static_cast<char>('0' + self.initializers_);
    self.order_ += ';';
    self.initializers_ += 1U;
    return holder;
  }

  static void* __fastcall initialize_render_block(
      void* block, void*, std::uint32_t first, std::uint32_t second,
      std::uint32_t third, std::uint32_t count) noexcept {
    auto& self = *active_;
    const auto index = self.render_blocks_;
    self.order_ += 'r';
    self.order_ += static_cast<char>('0' + index);
    self.order_ += ';';
    self.render_blocks_ += 1U;
    self.render_arguments_match_ =
        self.render_arguments_match_ && first == 0U && second == 0U &&
        third == 0U && count == 0x26U &&
        self.object_offset(block) == 0x114U + index * 0x20U;
    return block;
  }

  static std::uint32_t __fastcall allocate_holder(
      void* holder, void*, std::uint32_t size, std::uint8_t flags) noexcept {
    auto& self = *active_;
    const auto index = self.allocations_;
    self.order_ += 'a';
    self.order_ += static_cast<char>('0' + index);
    self.order_ += ';';
    if (index < self.holder_offsets_.size()) {
      self.holder_offsets_[index] = self.object_offset(holder);
      self.allocation_sizes_[index] = size;
      self.allocation_flags_[index] = flags;
    }
    self.allocations_ += 1U;
    return ((self.vector_.failure_mask >> index) & 1U) == 0U ? 1U : 0U;
  }

  static void __cdecl report_allocation_error(const char* message) noexcept {
    auto& self = *active_;
    const auto address = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(message));
    self.order_ += 'e';
    self.order_ += static_cast<char>('0' + self.errors_);
    self.order_ += ';';
    if (self.errors_ < self.error_texts_.size()) {
      self.error_texts_[self.errors_] = address;
      self.error_count_[self.errors_] = 1U;
    }
    self.errors_ += 1U;
  }

  inline static DialogSessionConstructorHarness* active_ = nullptr;
  const DialogSessionConstructorVector& vector_;
  std::array<std::uint8_t, 0x300> object_{};
  std::uint32_t initializers_ = 0;
  std::uint32_t render_blocks_ = 0;
  std::uint32_t allocations_ = 0;
  std::uint32_t errors_ = 0;
  bool render_arguments_match_ = true;
  std::array<std::uint32_t, 4> holder_offsets_{};
  std::array<std::uint32_t, 4> allocation_sizes_{};
  std::array<std::uint8_t, 4> allocation_flags_{};
  std::array<std::uint32_t, 4> error_texts_{};
  std::array<std::uint32_t, 4> error_count_{};
  std::string order_;
};

class DialogSessionLifecycleHarness {
 public:
  DialogSessionLifecycleHarness() {
    object_.fill(0xa5U);
    active_ = this;
  }

  ~DialogSessionLifecycleHarness() {
    caocao::native::reset_dialog_session_clear_dependencies();
    caocao::native::reset_dialog_session_destroy_dependencies();
    active_ = nullptr;
  }

  DialogSessionLifecycleResult run_clear() {
    order_.clear();
    caocao::native::dialog_session_clear_dependencies() = {
        &release_holder,
    };
    caocao::native::clear_command_images_45c01b(object_.data());
    return output(true);
  }

  DialogSessionLifecycleResult run_destroy(std::uint32_t flags) {
    order_.clear();
    caocao::native::dialog_session_destroy_dependencies() = {
        &clear_images,
        &free_block,
    };
    void* const result =
        caocao::native::destroy_game_session_45f680(
            object_.data(), nullptr, flags);
    return output(result == object_.data());
  }

 private:
  std::uint32_t object_offset(const void* pointer) const noexcept {
    const auto* byte = static_cast<const std::uint8_t*>(pointer);
    if (byte < object_.data() ||
        byte >= object_.data() + static_cast<std::ptrdiff_t>(object_.size())) {
      return 0xffffffffU;
    }
    return static_cast<std::uint32_t>(byte - object_.data());
  }

  static void __fastcall release_holder(void* holder) noexcept {
    auto& self = *active_;
    self.order_ += 'h';
    self.order_ += dialog_constructor_hex8(self.object_offset(holder));
    self.order_ += ';';
  }

  static void __fastcall clear_images(void* object) noexcept {
    auto& self = *active_;
    self.order_ += 'c';
    self.order_ += self.object_offset(object) == 0U ? '1' : '0';
    self.order_ += ';';
  }

  static void __cdecl free_block(std::uint32_t block) noexcept {
    auto& self = *active_;
    self.order_ += 'f';
    self.order_ += block == static_cast<std::uint32_t>(
                                  reinterpret_cast<std::uintptr_t>(
                                      self.object_.data()))
                       ? '1' : '0';
    self.order_ += ';';
  }

  DialogSessionLifecycleResult output(bool result_matches) const {
    DialogSessionLifecycleResult result;
    result.result_matches = result_matches;
    result.order = order_;
    result.hash = dialog_constructor_hash(object_);
    result.object = object_;
    return result;
  }

  inline static DialogSessionLifecycleHarness* active_ = nullptr;
  std::array<std::uint8_t, 0x300> object_{};
  std::string order_;
};

class DialogSessionOrderHarness {
 public:
  DialogSessionOrderHarness() {
    object_.fill(0xa5U);
    active_ = this;
  }

  ~DialogSessionOrderHarness() {
    caocao::native::reset_dialog_session_order_dependencies();
    active_ = nullptr;
  }

  DialogSessionOrderResult run(std::uint32_t mode) {
    object_.fill(0xa5U);
    store_u32(0x00U, 0x11223344U);
    store_u32(0x04U, 9U);
    called_ = false;
    comparator_ = 0;
    count_ = 0;
    direction_ = 0;
    context_ = 0;
    bytes_offset_ = 0xffffffffU;
    caocao::native::dialog_session_order_dependencies() = {
        &sort_bytes,
        nullptr,
        nullptr,
        nullptr,
    };
    caocao::native::order_session_45de9c(object_.data(), nullptr, mode);

    DialogSessionOrderResult result;
    result.called = called_;
    result.comparator = comparator_;
    result.count = count_;
    result.direction = direction_;
    result.context = context_;
    result.bytes_offset = bytes_offset_;
    result.hash = dialog_constructor_hash(object_);
    result.object = object_;
    return result;
  }

  DialogSessionOrderResult run_refresh(std::uint32_t mode) {
    object_.fill(0xa5U);
    store_u32(0x00U, 0x11223344U);
    store_u32(0x04U, 9U);
    called_ = false;
    comparator_ = 0;
    count_ = 0;
    direction_ = 0;
    context_ = 0;
    bytes_offset_ = 0xffffffffU;
    caocao::native::dialog_session_order_dependencies() = {
        &sort_bytes,
        nullptr,
        nullptr,
        nullptr,
    };
    caocao::native::dialog_session_order_state().active_mode = mode;
    caocao::native::refresh_session_order_45f7d0(object_.data());
    caocao::native::reset_dialog_session_order_state();

    DialogSessionOrderResult result;
    result.called = called_;
    result.comparator = comparator_;
    result.count = count_;
    result.direction = direction_;
    result.context = context_;
    result.bytes_offset = bytes_offset_;
    result.hash = dialog_constructor_hash(object_);
    result.object = object_;
    return result;
  }

 private:
  void store_u32(std::uint32_t offset, std::uint32_t value) noexcept {
    std::memcpy(object_.data() + offset, &value, sizeof(value));
  }

  static void __cdecl sort_bytes(
      void* bytes, std::uint32_t count,
      caocao::native::DialogSessionByteComparatorEntry compare,
      std::uint32_t direction, std::uint32_t context) noexcept {
    auto& self = *active_;
    self.called_ = true;
    self.comparator_ = native_comparator_address(compare);
    self.count_ = count;
    self.direction_ = direction;
    self.context_ = context;
    const auto* byte = static_cast<const std::uint8_t*>(bytes);
    if (byte >= self.object_.data() &&
        byte < self.object_.data() + self.object_.size()) {
      self.bytes_offset_ = static_cast<std::uint32_t>(
          byte - self.object_.data());
    }
  }

  static std::uint32_t native_comparator_address(
      caocao::native::DialogSessionByteComparatorEntry compare) noexcept {
    if (compare == &caocao::native::compare_session_mode0_45dcee) {
      return 0x0045dceeU;
    }
    if (compare == &caocao::native::compare_session_mode1_45dd32) {
      return 0x0045dd32U;
    }
    if (compare == &caocao::native::compare_session_mode2_45dd81) {
      return 0x0045dd81U;
    }
    if (compare == &caocao::native::compare_session_mode3_45ddd0) {
      return 0x0045ddd0U;
    }
    if (compare == &caocao::native::compare_session_mode4_45de14) {
      return 0x0045de14U;
    }
    if (compare == &caocao::native::compare_session_mode5_45de58) {
      return 0x0045de58U;
    }
    return static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(compare));
  }

  inline static DialogSessionOrderHarness* active_ = nullptr;
  std::array<std::uint8_t, 0x300> object_{};
  bool called_ = false;
  std::uint32_t comparator_ = 0;
  std::uint32_t count_ = 0;
  std::uint32_t direction_ = 0;
  std::uint32_t context_ = 0;
  std::uint32_t bytes_offset_ = 0xffffffffU;
};

}  // namespace caocao::test_support
