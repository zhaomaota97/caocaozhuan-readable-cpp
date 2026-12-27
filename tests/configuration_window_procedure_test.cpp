#include <configuration_window_procedure_fixture.hpp>

#include <caocao/native/native_object_lifecycle.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace configuration_window_procedure_test_support;
  using namespace caocao::native;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR
      "/tests/vectors/configuration_window_procedure.tsv");
  if (vectors.size() != 24U) return 1;

  reset_configuration_window_dependencies();
  const auto descriptor = configuration_window_dependencies().item_descriptor;
  if (descriptor == nullptr || descriptor(0) != 0x00086430) return 2;
  set_native_image_mapped(true);
  if (descriptor(0) != static_cast<std::intptr_t>(0x00486430U) ||
      descriptor(4) != static_cast<std::intptr_t>(0x00486450U)) {
    set_native_image_mapped(false);
    return 3;
  }
  set_native_image_mapped(false);
  reset_configuration_window_dependencies();

  const auto initialize = run(vectors[0]);
  if (!contains(initialize,
                "query-mask:mask=00002000;get-item:id=0000040c;"
                "session:item=0000140c:state=00000001")) return 10;
  if (!contains(initialize,
                "query-mask:mask=00001000;get-item:id=0000040d;"
                "session:item=0000140d:state=00000001")) return 11;
  if (!contains(initialize,
                "query-mask:mask=00000800;get-item:id=000003ee;"
                "session:item=000013ee:state=00000001")) return 12;
  if (!contains(initialize,
                "get-item:id=00000413;"
                "session:item=00001413:state=00000001")) return 13;
  if (!contains(initialize,
                "get-item:id=00000410;"
                "session:item=00001410:state=00000001")) return 14;
  if (!contains(initialize,
                "send:item=000015d0:message=0000014b")) return 15;
  if (!contains(initialize,
                "send:item=000015d0:message=00000143:wparam=00000000:"
                "lparam=mode-four")) return 16;
  if (!contains(initialize,
                "read-resource-mode;send:item=000015d0:message=0000014e:"
                "wparam=00000004")) return 17;

  const auto dialog = run(vectors[1]);
  if (!contains(dialog,
                "query-mask:mask=00002000;get-item:id=0000040c;"
                "session:item=0000140c:state=00000001")) return 20;
  if (!contains(dialog, "output=00000001")) return 21;

  const auto draw_item = run(vectors[2]);
  if (!contains(draw_item,
                "get-item:id=000005d0;"
                "send:item=000015d0:message=00000147:wparam=00000000:"
                "lparam=00000000;apply-mode:value=00000003:mode=00000000;"
                "draw-list:item=00002000:mode=00000001:point=00000000;"
                "apply-mode:value=00000007:mode=00000000;output=00000000")) {
    return 22;
  }
  const auto styled = run(vectors[3]);
  if (!contains(styled,
                "draw-styled:dc=00003001:window=00003002:mode=00000001:"
                "rectangle=00000000")) return 23;
  const auto owner = run(vectors[4]);
  if (!contains(owner,
                "draw-border:dc=00003003:window=00003004:mode=00000001:"
                "rectangle=00000000")) return 24;
  const auto border = run(vectors[5]);
  if (!contains(border,
                "draw-owner:dc=00003005:window=00003006:mode=00000001:"
                "parameters=00000000:rectangle=00000000")) return 25;

  const auto command_ok = run(vectors[6]);
  if (!contains(command_ok,
                "apply-selection:parent=00001777;end-dialog:result=00000001;"
                "output=00000000")) return 26;
  const auto command_cancel = run(vectors[7]);
  if (command_cancel !=
      "end-dialog:result=00000001;output=00000000") return 27;
  const auto combo = run(vectors[8]);
  if (!contains(combo,
                "invalidate:window=00001777:rectangle=00000000:erase=00000001;"
                "update:window=00001777;output=00000000")) return 28;
  if (!contains(run(vectors[9]),
                "reparent:parent=00001777;output=00000000")) return 29;
  if (!contains(run(vectors[10]),
                "repaint:window=00001777:ignored=0000002a;"
                "output=00000000")) return 30;
  if (run(vectors[11]) != "output=00000000") return 31;

  if (run(vectors[12]) !=
      "output=00000001;selection=f0f0f0f0") return 40;
  if (run(vectors[13]) !=
      "draw-list:item=00002000:mode=00000001:point=00000000;"
      "output=00000001;selection=f0f0f0f0") return 41;
  if (run(vectors[14]) !=
      "draw-styled:dc=00003001:window=00003002:mode=00000001:"
      "rectangle=00000000;output=00000001;selection=f0f0f0f0") return 42;
  if (run(vectors[15]) !=
      "draw-border:dc=00003003:window=00003004:mode=00000001:"
      "rectangle=00000000;output=00000001;selection=f0f0f0f0") return 43;
  if (run(vectors[16]) !=
      "draw-owner:dc=00003005:window=00003006:mode=00000001:"
      "parameters=00000000:rectangle=00000000;"
      "output=00000001;selection=f0f0f0f0") return 44;
  if (run(vectors[17]) !=
      "reparent:parent=00001777;output=00000001;"
      "selection=f0f0f0f0") return 45;
  if (run(vectors[18]) !=
      "repaint:window=00001777:ignored=0000002a;"
      "output=00000001;selection=f0f0f0f0") return 46;
  if (run(vectors[19]) !=
      "end-dialog:result=00000001;output=00000000;"
      "selection=00000000") return 47;
  if (run(vectors[20]) !=
      "end-dialog:result=00000001;output=00000000;"
      "selection=00000001") return 48;
  if (run(vectors[21]) !=
      "end-dialog:result=00000001;output=00000000;"
      "selection=00000002") return 49;
  if (run(vectors[22]) !=
      "end-dialog:result=00000001;output=00000001;"
      "selection=00000003") return 50;
  if (run(vectors[23]) !=
      "end-dialog:result=00000001;output=00000000;"
      "selection=00000000") return 51;
  return 0;
}
