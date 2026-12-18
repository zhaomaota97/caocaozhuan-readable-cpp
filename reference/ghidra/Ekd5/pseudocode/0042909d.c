/* Ghidra pseudocode, not original source. Address: 0042909d */

undefined4 __cdecl
FUN_0042909d(ushort param_1,ushort param_2,ushort param_3,undefined2 param_4,ushort param_5,
            ushort param_6)

{
  if (0x12 < param_6) {
    param_6 = 0;
  }
  FUN_00428eb0(param_1 | 0x1000,param_2,param_3,param_4,3,3,1,param_5 & 3,param_6);
  return 0xffff;
}

