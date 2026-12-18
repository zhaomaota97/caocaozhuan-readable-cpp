/* Ghidra pseudocode, not original source. Address: 0040727b */

void __fastcall FUN_0040727b(void *param_1)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  byte bVar3;
  
  bVar1 = FUN_0040b8b0(&DAT_004abfa0 + (uint)*(byte *)((int)param_1 + 0x2b) * 0x1b);
  bVar3 = 0xff;
  uVar2 = FUN_00407c0e(param_1,extraout_EDX,7);
  FUN_0047fab5(bVar1,(byte)uVar2,bVar3);
  return;
}

