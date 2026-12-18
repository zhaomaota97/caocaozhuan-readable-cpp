/* Ghidra pseudocode, not original source. Address: 0040f501 */

void __cdecl
FUN_0040f501(int param_1,int param_2,int param_3,int param_4,uint param_5,byte *param_6)

{
  FUN_0047d239((param_5 & 0xff00) >> 8,param_5 & 0xff,0);
  FUN_0047e382((byte *)(param_1 << 3),param_2,param_3 << 3,param_4,param_6);
  return;
}

