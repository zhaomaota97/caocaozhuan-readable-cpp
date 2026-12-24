/* Ghidra pseudocode, not original source. Address: 100046e5 */


/* WARNING: This is an inlined function */

void __fastcall __security_check_cookie(uintptr_t _StackCookie)

{
  if (_StackCookie == DAT_10008550) {
    return;
  }
  report_failure();
  return;
}

