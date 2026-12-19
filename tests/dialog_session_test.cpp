#include <support/dialog_session_harness.hpp>

#include <cstdlib>
#include <string>

namespace {

void require(bool condition) {
  if (!condition) std::abort();
}

caocao::test_support::DialogSessionVector default_vector() {
  caocao::test_support::DialogSessionVector vector;
  vector.active_count = 1;
  vector.limit = 7;
  for (std::size_t index = 0; index < vector.selected.size(); ++index) {
    vector.selected[index] = static_cast<std::uint8_t>(index);
  }
  return vector;
}

}  // namespace

int main() {
  using caocao::test_support::DialogSessionHarness;
  {
    const auto vector = default_vector();
    DialogSessionHarness harness(vector);
    const auto result = harness.run();
    require(result.result_is_table);
    require(result.allocation_size == 0x214U);
    require(result.object_slot_matches);
    require(result.exchange_value == 0xe3a5c17bU);
    require(result.secondary_state == 0);
    require(result.initialize_called);
    require(result.initialize_object_matches);
    require(result.initialize_units_matches);
    require(result.initialize_count_matches);
    require(result.initialize_limit_matches);
    require(result.dialog_called);
    require(result.dialog_instance_matches);
    require(result.dialog_parent_matches);
    require(result.dialog_resource_matches);
    require(result.dialog_procedure_matches);
    require(result.dialog_parameter_matches);
    require(!result.message_called);
    require(result.destroy_called);
    require(result.destroy_object_matches);
    require(result.destroy_flags_matches);
    require(result.getters == 15U);
    require(result.resolvers == 15U);
    require(result.all_getter_objects_match);
    require(result.all_resolver_objects_match);
    std::string expected_order = "xanxsd";
    for (std::size_t index = 0; index < 15; ++index) {
      expected_order += "gr";
    }
    expected_order += 'k';
    require(result.order == expected_order);
    for (std::size_t index = 0; index < 15; ++index) {
      require(result.values[index] == 0x60000000U + index);
    }
    for (std::size_t index = 15; index < result.values.size(); ++index) {
      require(result.values[index] == 0);
    }
  }

  {
    auto vector = default_vector();
    vector.name = "allocation-failure";
    vector.allocation_succeeds = false;
    DialogSessionHarness harness(vector);
    const auto result = harness.run();
    require(!result.result_is_table);
    require(result.allocation_size == 0x214U);
    require(result.object_slot_matches);
    require(result.message_called);
    require(result.message_parent_matches);
    require(result.message_text_matches);
    require(result.message_caption_matches);
    require(result.message_type_matches);
    require(!result.dialog_called);
    require(!result.initialize_called);
    require(!result.destroy_called);
    require(result.order == "xaxe");
    for (std::size_t index = 0; index < result.values.size(); ++index) {
      const auto expected = index == 15 ? 0x13572468U : 0xa5a5a5a5U;
      require(result.values[index] == expected);
    }
    require(result.secondary_state == 0x13572468U);
    require(result.exchange_value == 0xe3a5c17bU);
  }

  {
    auto vector = default_vector();
    vector.name = "mixed";
    for (std::size_t index = 1; index < vector.selected.size(); index += 2) {
      vector.selected[index] = 0xffU;
    }
    DialogSessionHarness harness(vector);
    const auto result = harness.run();
    require(result.getters == 15U);
    require(result.resolvers == 8U);
    for (std::size_t index = 0; index < result.values.size(); ++index) {
      std::uint32_t expected = 0;
      if (index < 15 && (index % 2) == 0) {
        expected = 0x60000000U + index;
      }
      require(result.values[index] == expected);
    }
  }
  return 0;
}
