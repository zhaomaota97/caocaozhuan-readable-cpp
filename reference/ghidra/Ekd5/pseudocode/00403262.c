/* Ghidra pseudocode, not original source. Address: 00403262 */

undefined4 __fastcall FUN_00403262(int param_1)

{
  undefined4 local_c;
  
  if (((*(char *)(param_1 + 0x58) == '\0') && (*(char *)(param_1 + 0x40) != '\x02')) ||
     (*(char *)(param_1 + 0x40) == '\x03')) {
    local_c = 1;
  }
  else {
    local_c = 0;
  }
  return local_c;
}

