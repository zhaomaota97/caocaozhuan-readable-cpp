/* Ghidra pseudocode, not original source. Address: 00451913 */

void __cdecl
FUN_00451913(byte *param_1,HGLOBAL param_2,uint param_3,int param_4,byte *param_5,undefined4 param_6
            )

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_00455d83((undefined4 *)&DAT_004b4250);
  if (iVar1 == 0) {
    iVar1 = FUN_00455e6b(0x4b4250);
    iVar1 = iVar1 + 0x28;
    iVar2 = FUN_00455e44(0x4b4250);
    FUN_0047d281(0,0x28,iVar2,iVar1);
    FUN_0047d1f1(param_6,0,0);
    FUN_0047e09b(param_1,param_2,param_3,param_4,param_5);
    FUN_0047d1f1(0,0,0);
  }
  else {
    iVar1 = FUN_00455e6b(0x4b4250);
    iVar1 = iVar1 + 0x38;
    iVar2 = FUN_00455e44(0x4b4250);
    FUN_0047d281(0,0x38,iVar2,iVar1);
    FUN_0047d1f1(param_6,0,0);
    FUN_0047e09b(param_1,param_2,param_3,param_4,param_5);
    FUN_0047d1f1(0,0,0);
  }
  return;
}

