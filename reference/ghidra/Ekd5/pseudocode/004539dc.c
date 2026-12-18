/* Ghidra pseudocode, not original source. Address: 004539dc */

void __thiscall FUN_004539dc(void *this,undefined4 param_1,undefined1 param_2,int param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined1 uVar3;
  
  *(undefined1 *)((int)this + 0x1b85) = param_2;
  FUN_004065a0((void *)((int)this + 0x1b86),(undefined1 *)&param_1);
  uVar3 = 0;
  uVar2 = 0x640;
  puVar1 = (undefined4 *)FUN_0040e090(&DAT_004af4a8);
  FUN_0047fd13(puVar1,uVar2,uVar3);
  if (*(char *)((int)this + 0x1b85) != -1) {
    FUN_00452898(this,param_3);
  }
  return;
}

