/* Ghidra pseudocode, not original source. Address: 00437ce9 */

void __cdecl FUN_00437ce9(byte param_1,byte param_2,char param_3)

{
  byte bVar1;
  byte bVar2;
  
  for (bVar1 = 0; bVar1 < DAT_004b422d; bVar1 = bVar1 + 1) {
    for (bVar2 = 0; bVar2 < DAT_004b422c; bVar2 = bVar2 + 1) {
      FUN_00437a04(bVar2,bVar1,param_1,(uint)param_2,param_3);
    }
  }
  return;
}

