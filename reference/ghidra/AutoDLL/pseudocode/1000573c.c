/* Ghidra pseudocode, not original source. Address: 1000573c */


void __cdecl FUN_1000573c(int param_1)

{
  code *pcVar1;
  
  if ((code *)PTR_guard_check_icall_100161d4 != guard_check_icall) {
    if ((*(uint *)(param_1 + 0xc4) < *(uint *)((int)Self + 8)) ||
       (*(uint *)((int)Self + 4) < *(uint *)(param_1 + 0xc4))) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)();
    }
  }
  return;
}

