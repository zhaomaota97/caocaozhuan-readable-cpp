/* Ghidra pseudocode, not original source. Address: 10008dda */


void __cdecl FUN_10008dda(undefined4 *param_1,undefined4 *param_2)

{
  code *pcVar1;
  
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    pcVar1 = (code *)*param_1;
    if (pcVar1 != (code *)0x0) {
      (*(code *)PTR_guard_check_icall_100161d4)();
      (*pcVar1)();
    }
  }
  return;
}

