#include <windows.h>

#include <cstdlib>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const HMODULE module = ::LoadLibraryA(argv[1]);
  if (module == nullptr) return 1;
  const HANDLE ready = ::CreateEventA(nullptr, TRUE, TRUE, argv[1]);
  if (ready != nullptr) (void)::SetEvent(ready);
  for (;;) ::Sleep(1000);
}
