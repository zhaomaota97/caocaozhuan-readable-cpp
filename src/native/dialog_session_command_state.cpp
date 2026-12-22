#include <caocao/native/dialog_session_command_state.hpp>

#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {

void __fastcall reset_dialog_session_command_state(
    void* session, void* unused_edx) noexcept {
  static_cast<void>(unused_edx);
  clear_list_state(session);
}

}  // namespace caocao::native
