#include <action_dialog_selection_commit_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_dialog_selection_commit_test_support::load_vectors(argv[1])) {
    const auto output =
        action_dialog_selection_commit_test_support::run(vector);
    std::cout << output.events << "record="
              << action_dialog_selection_commit_test_support::record_hex(
                     output.record.data())
              << " state="
              << action_dialog_selection_commit_test_support::hex32(output.state)
              << '\n';
  }
  return 0;
}
