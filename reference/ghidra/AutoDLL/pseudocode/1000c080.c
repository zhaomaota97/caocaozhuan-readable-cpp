/* Ghidra pseudocode, not original source. Address: 1000c080 */


uint __cdecl FUN_1000c080(uint param_1,uint param_2)

{
  if (param_1 < param_2) {
    return 0xffffffff;
  }
  return (uint)(param_2 < param_1);
}

