/* Ghidra pseudocode, not original source. Address: 0041973c */

void __fastcall
FUN_0041973c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            uint param_5)

{
  bool bVar1;
  int iVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar3;
  int local_70;
  ushort local_68 [50];
  
  local_70 = 0;
  iVar2 = FUN_00426af3(param_1,param_2);
  if ((((param_5 & 0xffff) == 0x56b) && (param_5 >> 0x10 == 0)) &&
     (bVar1 = FUN_0041a028(&DAT_00496f38,(byte)param_3), CONCAT31(extraout_var,bVar1) != 0)) {
    FUN_004759bc(0);
    FUN_0041a0c0(&DAT_00496f38);
    FUN_0041e5f6();
    switch(param_3) {
    case 0:
      if ((DAT_00496f54 != 0) && (iVar2 != 0)) {
        uVar3 = FUN_0040d28f(0x4b0770);
        uVar3 = FUN_0041a170((int)(&DAT_004aeb68 + (uVar3 & 0xff) * 0x28));
        iVar2 = FUN_00406760(uVar3);
        wsprintfA((LPSTR)local_68,&DAT_0048b47c,iVar2);
        FUN_0042d5f1(local_68,0,0);
        FUN_0042d5f1((ushort *)&DAT_0048b48c,uVar3,0);
        DAT_00496f54 = 0;
      }
      FUN_00461d18(1);
      break;
    case 1:
      if ((DAT_00496f50 != 0) && (iVar2 != 0)) {
        uVar3 = FUN_0040d28f(0x4b0770);
        uVar3 = FUN_0041a170((int)(&DAT_004aeb68 + (uVar3 & 0xff) * 0x28));
        iVar2 = FUN_00406760(uVar3);
        wsprintfA((LPSTR)local_68,&DAT_0048b494,iVar2);
        FUN_0042d5f1(local_68,0,0);
        FUN_0042d5f1((ushort *)&DAT_0048b4a4,uVar3,0);
        DAT_00496f50 = 0;
      }
      FUN_00461d18(0);
      break;
    case 2:
      if ((DAT_00496f4c != 0) && (iVar2 != 0)) {
        uVar3 = FUN_0040d28f(0x4b0770);
        uVar3 = FUN_0045f670((undefined4 *)(&DAT_004aeb68 + (uVar3 & 0xff) * 0x28));
        iVar2 = FUN_00406760(uVar3);
        wsprintfA((LPSTR)local_68,&DAT_0048b4ac,iVar2);
        FUN_0042d5f1(local_68,0,0);
        FUN_0042d5f1((ushort *)&DAT_0048b4bc,uVar3,0);
        DAT_00496f4c = 0;
      }
      FUN_00461cb0();
      break;
    case 3:
      bVar1 = FUN_0041856a();
      local_70 = CONCAT31(extraout_var_00,bVar1);
      if (local_70 != 0) {
        ShowWindow(DAT_004b7508,0);
        FUN_0042c858(0);
        DAT_004ae4c0 = 1;
      }
    }
    if (local_70 == 0) {
      DAT_00496f48 = 0;
      uVar3 = FUN_0042c88d();
      FUN_004759bc(uVar3);
    }
  }
  return;
}

