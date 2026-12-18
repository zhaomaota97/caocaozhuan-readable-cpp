/* Ghidra pseudocode, not original source. Address: 004498e0 */

void __fastcall FUN_004498e0(undefined4 *param_1)

{
  bool bVar1;
  byte bVar2;
  undefined3 extraout_var;
  int iVar3;
  
  FUN_0043fd34((void *)param_1[2],param_1[0xb]);
  FUN_0043fd34((void *)param_1[0xd],param_1[0x16]);
  *param_1 = 0;
  FUN_0042c646(0x1e);
  FUN_00453b13(&DAT_004b4250);
  FUN_004745fe(&DAT_004b69b8,(uint)*(byte *)(param_1 + 0x19));
  bVar1 = FUN_0043ff54(param_1[0xd]);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_00450984(*(byte *)((int)param_1 + 0x3d),*(byte *)((int)param_1 + 0x11),0,0,param_1[0x21],0,0
                 ,1);
    iVar3 = 1;
    bVar2 = FUN_00406650(param_1[0xc]);
    FUN_00408950((void *)param_1[0xc],(uint)bVar2 + param_1[0x21],iVar3);
  }
  return;
}

