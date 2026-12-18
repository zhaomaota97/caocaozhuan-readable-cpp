/* Ghidra pseudocode, not original source. Address: 00437bfa */

void __cdecl FUN_00437bfa(undefined1 *param_1,undefined1 param_2,char param_3,byte param_4)

{
  byte bVar1;
  undefined1 *puVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar3;
  undefined4 local_8;
  
  FUN_00418cd0(&local_8,0xff,0xff);
  uVar3 = extraout_EDX;
  for (bVar1 = 0; bVar1 < 4; bVar1 = bVar1 + 1) {
    puVar2 = FUN_004359f5(param_1,CONCAT31((int3)((uint)uVar3 >> 8),bVar1));
    puVar2 = FUN_004065a0(&local_8,puVar2);
    uVar3 = extraout_EDX_00;
    if ((local_8 & 0xff) != 0xff) {
      FUN_00437a04((byte)local_8,local_8._1_1_,param_4,CONCAT31((int3)((uint)puVar2 >> 8),param_2),
                   param_3);
      uVar3 = extraout_EDX_01;
    }
  }
  return;
}

