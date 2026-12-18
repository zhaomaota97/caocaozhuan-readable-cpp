/* Ghidra pseudocode, not original source. Address: 00437c7a */

void __cdecl FUN_00437c7a(char *param_1,undefined1 param_2,char param_3,byte param_4)

{
  byte bVar1;
  undefined4 in_EAX;
  undefined4 uVar2;
  
  bVar1 = 0;
  while (bVar1 < 4) {
    uVar2 = FUN_00437a04(*param_1 + (char)*(undefined4 *)(&DAT_0048df48 + (uint)bVar1 * 8),
                         param_1[1] + (char)*(undefined4 *)(&DAT_0048df4c + (uint)bVar1 * 8),param_4
                         ,CONCAT31((int3)((uint)in_EAX >> 8),param_2),param_3);
    bVar1 = bVar1 + 1;
    in_EAX = CONCAT31((int3)((uint)uVar2 >> 8),bVar1);
  }
  return;
}

