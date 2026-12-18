/* Ghidra pseudocode, not original source. Address: 0047ade4 */

void __thiscall FUN_0047ade4(void *this,int param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort *puVar3;
  undefined2 extraout_var;
  undefined4 extraout_EDX;
  
  if (-1 < param_1) {
    puVar3 = (ushort *)FUN_00463f9c(this,param_1);
    uVar2 = FUN_00409500(puVar3);
    FUN_00479795(CONCAT22(extraout_var,uVar2));
    if (*(int *)((int)this + 0x54) != 0) {
      bVar1 = FUN_00477adc(puVar3);
      FUN_00453e32(&DAT_004b4250);
      FUN_00455298(&DAT_004b4250,CONCAT31((int3)((uint)extraout_EDX >> 8),bVar1));
    }
    SetActiveWindow(DAT_004b7508);
  }
  return;
}

