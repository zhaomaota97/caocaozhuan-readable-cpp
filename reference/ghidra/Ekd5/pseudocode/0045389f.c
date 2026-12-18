/* Ghidra pseudocode, not original source. Address: 0045389f */

void FUN_0045389f(void)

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
    puVar2 = FUN_004359f5(&stack0x00000004,CONCAT31((int3)((uint)uVar3 >> 8),bVar1));
    FUN_004065a0(&local_8,puVar2);
    uVar3 = extraout_EDX_00;
    if ((local_8 & 0xff) != 0xff) {
      FUN_00453840((byte)local_8,local_8._1_1_);
      uVar3 = extraout_EDX_01;
    }
  }
  return;
}

