#include <caocao/native/window_placement.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using caocao::native::FloatingWindowHost;
using caocao::native::FloatingWindowPreparationHost;
using caocao::native::Point32;
using caocao::native::Rect32;

namespace {

struct Object {
  std::uint32_t prefix{};
  std::uint32_t window{};
  std::uint32_t tail{};
};

struct Vector {
  std::string name;
  Point32 cursor{};
  Rect32 rectangle{};
  std::int32_t screen_width{};
  std::array<std::int32_t, 2> screen_heights{};
  std::uint32_t prepared_window{};
};

struct PreparationVector {
  std::string name;
  std::uint32_t initial_window{};
  std::uint32_t parent_window{};
  std::uint32_t mutated_window{};
  std::uint32_t cursor{};
};

struct PreparationObject {
  std::uint32_t prefix{};
  std::uint32_t window{};
  std::uint32_t embedded_prefix{};
  std::uint32_t embedded_marker{};
};

struct WindowCall {
  std::uint32_t window{};
  std::int32_t x{};
  std::int32_t y{};
  std::int32_t width{};
  std::int32_t height{};
  std::uint32_t flags{};
};

std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t begin = 0;
  while (true) {
    const auto end = line.find('\t', begin);
    fields.emplace_back(line.substr(begin, end - begin));
    if (end == std::string::npos) return fields;
    begin = end + 1;
  }
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) std::exit(2);
  std::string line;
  if (!std::getline(stream, line)) std::exit(2);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 11) std::exit(2);
    vectors.push_back({
        fields[0],
        {std::stoi(fields[1], nullptr, 0), std::stoi(fields[2], nullptr, 0)},
        {std::stoi(fields[3], nullptr, 0), std::stoi(fields[4], nullptr, 0),
         std::stoi(fields[5], nullptr, 0), std::stoi(fields[6], nullptr, 0)},
        std::stoi(fields[7], nullptr, 0),
        {std::stoi(fields[8], nullptr, 0), std::stoi(fields[9], nullptr, 0)},
        static_cast<std::uint32_t>(std::stoull(fields[10], nullptr, 0)),
    });
  }
  return vectors;
}

std::vector<PreparationVector> load_preparation_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) std::exit(2);
  std::string line;
  if (!std::getline(stream, line)) std::exit(2);
  std::vector<PreparationVector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 5) std::exit(2);
    vectors.push_back({
        fields[0],
        static_cast<std::uint32_t>(std::stoull(fields[1], nullptr, 0)),
        static_cast<std::uint32_t>(std::stoull(fields[2], nullptr, 0)),
        static_cast<std::uint32_t>(std::stoull(fields[3], nullptr, 0)),
        static_cast<std::uint32_t>(std::stoull(fields[4], nullptr, 0)),
    });
  }
  return vectors;
}

class RecordingHost final : public FloatingWindowHost {
 public:
  explicit RecordingHost(const Vector& vector) : vector_(vector) {}

  void update_char_bold() noexcept override { events_.emplace_back("bold"); }

  void prepare_window(void* object) noexcept override {
    events_.emplace_back("prepare");
    static_cast<Object*>(object)->window = vector_.prepared_window;
  }

  bool cursor_position(Point32& point) noexcept override {
    events_.emplace_back("cursor");
    point = vector_.cursor;
    return true;
  }

  bool window_rectangle(std::uint32_t window,
                        Rect32& rectangle) noexcept override {
    events_.emplace_back("rectangle:" + std::to_string(window));
    rectangle = vector_.rectangle;
    return true;
  }

  std::int32_t system_metric(std::uint32_t index) noexcept override {
    if (index == kSystemMetricScreenWidth) {
      events_.emplace_back("metric:0");
      return vector_.screen_width;
    }
    events_.emplace_back("metric:1");
    return vector_.screen_heights[height_index_++];
  }

  std::int32_t multiply_divide(std::int32_t number, std::int32_t numerator,
                               std::int32_t denominator) noexcept override {
    events_.emplace_back("muldiv:" + std::to_string(number) + ":" +
                         std::to_string(numerator) + ":" +
                         std::to_string(denominator));
    return caocao::native::mul_div(number, numerator, denominator);
  }

  bool set_window_position(std::uint32_t window, std::int32_t x,
                           std::int32_t y, std::int32_t width,
                           std::int32_t height,
                           std::uint32_t flags) noexcept override {
    events_.emplace_back("set");
    placement_ = {window, x, y, width, height, flags};
    return true;
  }

  [[nodiscard]] std::string row(const Object& object) const {
    std::ostringstream output;
    output << vector_.name << '\t';
    for (std::size_t index = 0; index < events_.size(); ++index) {
      if (index != 0) output << ',';
      output << events_[index];
    }
    output << '\t' << object.window << '\t' << placement_.window << '\t'
           << placement_.x << '\t' << placement_.y << '\t'
           << placement_.width << '\t' << placement_.height << '\t'
           << placement_.flags;
    return output.str();
  }

 private:
  const Vector& vector_;
  std::size_t height_index_{0};
  std::vector<std::string> events_;
  WindowCall placement_{};
};

class PreparationRecordingHost final
    : public FloatingWindowPreparationHost {
 public:
  explicit PreparationRecordingHost(const PreparationVector& vector)
      : vector_(vector) {}

  std::uint32_t parent_window(std::uint32_t window) noexcept override {
    events_.emplace_back("parent:" + std::to_string(window));
    return vector_.parent_window;
  }

  void enable_window(std::uint32_t window, std::int32_t enable) noexcept override {
    events_.emplace_back("enable:" + std::to_string(window) + ":" +
                         std::to_string(enable));
    object_->window = vector_.mutated_window;
  }

  void attach_embedded_window(void* embedded_object, std::uint32_t window,
                              std::uint32_t parent) noexcept override {
    events_.emplace_back("attach:" + std::to_string(window) + ":" +
                         std::to_string(parent));
    attached_ = embedded_object;
  }

  std::uint32_t load_cursor(std::uint32_t instance,
                            std::uint32_t resource) noexcept override {
    events_.emplace_back("load:" + std::to_string(instance) + ":" +
                         std::to_string(resource));
    return vector_.cursor;
  }

  void set_cursor(std::uint32_t cursor) noexcept override {
    events_.emplace_back("set-cursor:" + std::to_string(cursor));
    selected_ = cursor;
  }

  void set_object(PreparationObject* object) { object_ = object; }

  [[nodiscard]] std::string row() const {
    std::ostringstream output;
    output << vector_.name << '\t';
    for (std::size_t index = 0; index < events_.size(); ++index) {
      if (index != 0) output << ',';
      output << events_[index];
    }
    const auto attached_offset = attached_ == nullptr
        ? -1
        : static_cast<int>(static_cast<std::uint8_t*>(attached_) -
                           reinterpret_cast<std::uint8_t*>(object_));
    output << '\t' << object_->window << '\t' << attached_offset << '\t'
           << selected_;
    return output.str();
  }

 private:
  const PreparationVector& vector_;
  PreparationObject* object_{nullptr};
  void* attached_{nullptr};
  std::uint32_t selected_{0};
  std::vector<std::string> events_;
};

}  // namespace

int main(int argc, char** argv) {
  if (argc != 3) return 2;
  for (const auto& vector : load_vectors(argv[1])) {
    Object object{0x12345678, 0x11111111, 0xAABBCCDD};
    RecordingHost host(vector);
    caocao::native::place_floating_window(host, &object);
    std::cout << host.row(object) << '\n';
  }
  for (const auto& vector : load_preparation_vectors(argv[2])) {
    PreparationObject object{0x12345678, vector.initial_window, 0xAABBCCDD,
                             0x11223344};
    PreparationRecordingHost host(vector);
    host.set_object(&object);
    caocao::native::prepare_floating_window(host, &object);
    std::cout << host.row() << '\n';
  }
  return 0;
}
