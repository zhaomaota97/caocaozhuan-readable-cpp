#include <caocao/native/import_thunks.hpp>

#include <cstdint>

int main() {
  using namespace caocao::native;
  if (dde_client_transaction_entry() == nullptr) return 1;
  if (rtl_unwind_entry() == nullptr) return 2;
  return 0;
}
