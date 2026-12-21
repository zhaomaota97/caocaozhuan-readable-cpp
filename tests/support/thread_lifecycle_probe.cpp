#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/thread_lifecycle.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr std::size_t kObjectBytes = 0x40;

struct Event {
  std::uint32_t operation{};
  std::uint32_t argument0{};
  std::uint32_t argument1{};
  std::uint32_t result{};
};

struct Vector {
  std::string name;
  std::uint32_t address{};
  std::uint32_t argc{};
  std::uint32_t argument0{};
  std::uint32_t argument1{};
  std::uint32_t handle{};
  std::uint32_t thread_id{};
  std::uint32_t exit_code{};
  std::uint32_t priority_result{};
  std::uint32_t suspend_result{};
  std::uint32_t resume_result{};
  std::uint32_t terminate_result{};
  std::uint32_t pump_field{};
  std::uint32_t pump_mode{};
  std::array<std::uint8_t, kObjectBytes> initial{};
  std::uint32_t file_read_result{0x384000U};
  std::uint32_t file_close_result{1};
  std::uint32_t file_open_result{1};
  std::uint32_t running_polls{0};
};

std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const std::size_t tab = line.find('\t', start);
    fields.push_back(line.substr(start, tab - start));
    if (tab == std::string::npos) return fields;
    start = tab + 1;
  }
}

std::uint32_t parse_number(const std::string& text) {
  std::size_t start = 0;
  if (text.size() >= 2 && text[0] == '0' &&
      (text[1] == 'x' || text[1] == 'X')) {
    start = 2;
  }
  if (start == text.size()) std::abort();
  std::uint32_t value = 0;
  for (; start < text.size(); ++start) {
    const char digit = text[start];
    std::uint32_t nibble = 0;
    if (digit >= '0' && digit <= '9') {
      nibble = static_cast<std::uint32_t>(digit - '0');
    } else if (digit >= 'a' && digit <= 'f') {
      nibble = static_cast<std::uint32_t>(digit - 'a' + 10);
    } else if (digit >= 'A' && digit <= 'F') {
      nibble = static_cast<std::uint32_t>(digit - 'A' + 10);
    } else {
      std::abort();
    }
    value = (value << 4U) | nibble;
  }
  return value;
}

template <typename T>
T load(const std::array<std::uint8_t, kObjectBytes>& object,
       std::size_t offset) {
  T value{};
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

template <typename T>
void store(std::array<std::uint8_t, kObjectBytes>& object,
           std::size_t offset, T value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

std::array<std::uint8_t, kObjectBytes> parse_initial(
    const std::string& text) {
  std::array<std::uint8_t, kObjectBytes> bytes{};
  if (text.empty()) return bytes;
  std::size_t start = 0;
  while (start < text.size()) {
    const std::size_t comma = text.find(',', start);
    const std::string field = text.substr(start, comma - start);
    const std::size_t equals = field.find_first_of("=:");
    if (equals == std::string::npos) std::abort();
    const std::uint32_t offset = parse_number(field.substr(0, equals));
    if (offset > bytes.size() - sizeof(std::uint32_t) || offset % 4 != 0) {
      std::abort();
    }
    const std::uint32_t value = parse_number(field.substr(equals + 1));
    store<std::uint32_t>(bytes, offset, value);
    if (comma == std::string::npos) break;
    start = comma + 1;
  }
  return bytes;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) std::abort();
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() < 15) std::abort();
    Vector vector;
    vector.name = fields[0];
    vector.address = parse_number(fields[1]);
    vector.argc = parse_number(fields[2]);
    vector.argument0 = parse_number(fields[3]);
    vector.argument1 = parse_number(fields[4]);
    vector.handle = parse_number(fields[5]);
    vector.thread_id = parse_number(fields[6]);
    vector.exit_code = parse_number(fields[7]);
    vector.priority_result = parse_number(fields[8]);
    vector.suspend_result = parse_number(fields[9]);
    vector.resume_result = parse_number(fields[10]);
    vector.terminate_result = parse_number(fields[11]);
    vector.pump_field = parse_number(fields[12]);
    vector.pump_mode = parse_number(fields[13]);
    vector.initial = parse_initial(fields[14]);
    if (fields.size() >= 16 && !fields[15].empty()) {
      vector.file_read_result = parse_number(fields[15]);
    }
    if (fields.size() >= 17 && !fields[16].empty()) {
      vector.file_close_result = parse_number(fields[16]);
    }
    if (fields.size() >= 18 && !fields[17].empty()) {
      vector.file_open_result = parse_number(fields[17]);
    }
    if (fields.size() >= 19 && !fields[18].empty()) {
      vector.running_polls = parse_number(fields[18]);
    }
    if (vector.argc > 2 || vector.pump_mode > 4) std::abort();
    vectors.push_back(vector);
  }
  return vectors;
}

std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

std::uint32_t map_resource_lookup_result = 0;

std::uint32_t __fastcall probe_map_resource_lookup(void*, void*) {
  return map_resource_lookup_result;
}

class RecordingHost final : public caocao::native::ThreadLifecycleHost {
 public:
  explicit RecordingHost(const Vector& vector) : vector_(vector) {}

  void* create_thread(caocao::native::ThreadStartRoutine start,
                      std::uint32_t flags,
                      std::uint32_t* thread_id) override {
    *thread_id = vector_.thread_id;
    events.push_back({1, flags,
                      pointer_value(reinterpret_cast<const void*>(start)),
                      vector_.handle});
    return reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(vector_.handle));
  }

  bool set_thread_priority(void* handle, std::int32_t priority) override {
    events.push_back({2, pointer_value(handle),
                      static_cast<std::uint32_t>(priority),
                      vector_.priority_result});
    return vector_.priority_result != 0;
  }

  bool get_exit_code_thread(void* handle,
                            std::uint32_t* exit_code) override {
    if (vector_.running_polls == 0) {
      *exit_code = vector_.exit_code;
    } else {
      *exit_code = exit_poll_count < vector_.running_polls
                       ? vector_.exit_code : 0U;
    }
    ++exit_poll_count;
    events.push_back({3, pointer_value(handle), *exit_code, 1});
    return true;
  }

  std::uint32_t suspend_thread(void* handle) override {
    events.push_back({4, pointer_value(handle), 0,
                      vector_.suspend_result});
    return vector_.suspend_result;
  }

  std::uint32_t resume_thread(void* handle) override {
    events.push_back({5, pointer_value(handle), 0, vector_.resume_result});
    return vector_.resume_result;
  }

  bool terminate_thread(void* handle, std::uint32_t exit_code) override {
    events.push_back({6, pointer_value(handle), exit_code,
                      vector_.terminate_result});
    return vector_.terminate_result != 0;
  }

  void exit_current_thread(std::uint32_t exit_code) override {
    events.push_back({8, exit_code, 0, 0});
  }

  void pump_messages() override {
    auto* object = static_cast<std::uint8_t*>(pump_object);
    std::uint32_t field_value = 0;
    std::memcpy(&field_value, object + vector_.pump_field,
                sizeof(field_value));
    events.push_back({7, pump_count++, field_value, 0});
    if (vector_.pump_mode == 1) {
      const std::uint32_t zero = 0;
      std::memcpy(object, &zero, sizeof(zero));
    } else if (vector_.pump_mode == 2) {
      const std::uint32_t zero = 0;
      std::memcpy(object + 0x10, &zero, sizeof(zero));
    } else if (vector_.pump_mode == 3) {
      const std::uint32_t completed = 1;
      std::memcpy(object + 0x14, &completed, sizeof(completed));
    } else if (vector_.pump_mode == 4) {
      const std::uint32_t zero = 0;
      std::memcpy(object, &zero, sizeof(zero));
    }
  }

  void append_thread_cleanup_task() override {
    events.push_back({9, 0x47C638U, 0, 0});
  }

  [[noreturn]] void fatal_shutdown(std::int32_t) override {
    std::abort();
  }

  const Vector& vector_;
  void* pump_object{};
  std::uint32_t pump_count{};
  std::uint32_t exit_poll_count{};
  std::vector<Event> events;
};

class RecordingFileHost final : public caocao::native::ThreadStartDataHost {
 public:
  RecordingFileHost(const Vector& vector, std::vector<Event>& events)
      : vector_(vector), events_(events) {}

  bool open_thread_data(std::uint32_t source, void*& file) override {
    events_.push_back({10, source, 0, vector_.handle});
    file = vector_.file_open_result != 0
               ? reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                     vector_.handle))
               : nullptr;
    return vector_.file_open_result != 0;
  }

  std::uint32_t read_thread_data(void* file, void* destination,
                                 std::uint32_t bytes) override {
    events_.push_back({11, pointer_value(file), pointer_value(destination),
                       vector_.file_read_result});
    return vector_.file_read_result;
  }

  bool close_thread_data(void* file) override {
    events_.push_back({12, pointer_value(file), 0,
                       vector_.file_close_result});
    return vector_.file_close_result != 0;
  }

  const Vector& vector_;
  std::vector<Event>& events_;
};

std::uint32_t crc32(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t crc = 0xFFFFFFFFU;
  for (std::size_t i = 0; i < size; ++i) {
    crc ^= bytes[i];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xEDB88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

void print_hex(std::uint32_t value) {
  std::cout << std::hex << std::nouppercase << std::setfill('0')
            << std::setw(8) << value << std::dec;
}

std::uint32_t invoke(const Vector& vector,
                     std::array<std::uint8_t, kObjectBytes>& object,
                     RecordingHost& host) {
  using namespace caocao::native;
  void* const target = object.data();
  host.pump_object = target;
  switch (vector.address) {
    case 0x47C2AA:
      create_thread_object_47c2aa(
          host, target,
          reinterpret_cast<ThreadStartRoutine>(
              static_cast<std::uintptr_t>(vector.argument0)),
          static_cast<std::int32_t>(vector.argument1));
      return 0;
    case 0x47C2FF:
      set_thread_priority_47c2ff(
          host, target, static_cast<std::int32_t>(vector.argument0));
      return 0;
    case 0x47C32A:
      return thread_is_running_47c32a(host, target);
    case 0x47C368:
      suspend_thread_object_47c368(host, target);
      return 0;
    case 0x47C39A:
      resume_thread_object_47c39a(host, target);
      return 0;
    case 0x47C3CC:
      finish_or_wait_thread_47c3cc(host, target);
      return 0;
    case 0x47C434:
      terminate_thread_object_47c434(host, target);
      return 0;
    case 0x47C468:
      wait_and_terminate_thread_47c468(host, target);
      return 0;
    case 0x47C4A5:
      set_thread_wait_value_47c4a5(
          host, target, static_cast<std::int32_t>(vector.argument0));
      return 0;
    case 0x47C4DA:
      return initialize_thread_vector_47c4da(target) == target ? 0 : 1;
    case 0x47C521:
      return thread_is_running_wrapper_47c521(host, target);
    case 0x47C534:
      return field_u32_47c534(target);
    case 0x47C545:
      return field_u32_47c545(target);
    case 0x47C556:
      return field_u32_47c556(target);
    case 0x47C567:
      store_u32_47c567(target, vector.argument0);
      return 0;
    case 0x47C57D:
      store_u32_47c57d(target, vector.argument0);
      return 0;
    case 0x47C593:
      store_u32_47c593(target, vector.argument0);
      return 0;
    case 0x47C5A9:
      empty_thiscall_47c5a9(target);
      return 0;
    case 0x47C5B4:
      return start_thread_after_exit_47c5b4(
          host, target, vector.argument0, vector.argument1);
    case 0x44C36B:
      wait_map_resource_thread_44c36b(host, target);
      return 0;
    case 0x44C2E3: {
      reset_map_resource_filename_48e1f0();
      set_map_resource_selection_48baec(0xFFFFFFFFU);
      std::array<std::uint8_t, 0x40> thread_object{};
      map_resource_lookup_result = vector.argument1;
      set_map_resource_44c2e3(host, static_cast<std::uint8_t*>(target),
                              thread_object.data(), vector.argument0,
                              &probe_map_resource_lookup);
      std::uint32_t filename_first = 0;
      std::uint32_t filename_last = 0;
      std::memcpy(&filename_first,
                  map_resource_filename_48e1f0().data(), 4U);
      std::memcpy(&filename_last,
                  map_resource_filename_48e1f0().data() + 4U, 4U);
      host.events.push_back({
          14, static_cast<std::uint8_t*>(target)[0],
          0, filename_first});
      host.events.push_back({
          15, filename_last, map_resource_selection_48baec(), 0});
      return 0;
    }
    case 0x47C608:
      initialize_thread_manager_47c608(host, target);
      return 0;
    case 0x47C617:
      initialize_thread_global_47c617(target);
      return 0;
    case 0x47C626:
      append_thread_cleanup_47c626(host);
      return 0;
    case 0x47C647: {
      RecordingFileHost file_host(vector, host.events);
      return thread_file_entry_47c647(file_host, target);
    }
    case 0x47C66B: {
      RecordingFileHost file_host(vector, host.events);
      return load_thread_file_47c66b(file_host, target);
    }
    default:
      return 0xFFFFFFFFU;
  }
}

void print_events(const std::vector<Event>& events) {
  if (events.empty()) {
    std::cout << "none";
    return;
  }
  for (std::size_t index = 0; index < events.size(); ++index) {
    if (index != 0) std::cout << ',';
    print_hex(events[index].operation);
    std::cout << ':';
    print_hex(events[index].argument0);
    std::cout << ':';
    print_hex(events[index].argument1);
    std::cout << ':';
    print_hex(events[index].result);
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::cout << std::unitbuf;
  for (const auto& vector : load_vectors(argv[1])) {
    auto object = vector.initial;
    RecordingHost host(vector);
    const std::uint32_t result = invoke(vector, object, host);
    std::cout << "name=" << vector.name << " result=";
    print_hex(result);
    std::cout << " object=";
    print_hex(crc32(object.data(), object.size()));
    std::cout << " events=";
    print_events(host.events);
    std::cout << std::endl;
  }
  return 0;
}
