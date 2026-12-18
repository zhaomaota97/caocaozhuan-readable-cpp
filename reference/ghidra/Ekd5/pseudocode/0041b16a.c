/* Ghidra pseudocode, not original source. Address: 0041b16a */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __thiscall FUN_0041b16a(void *this,uint param_1)

{
  bool bVar1;
  undefined1 uVar2;
  undefined3 extraout_var;
  int iVar3;
  LPCSTR pCVar4;
  undefined3 extraout_var_00;
  LPCVOID pvVar5;
  undefined4 uVar6;
  uint local_12c;
  undefined *local_124;
  uint local_120 [65];
  DWORD local_1c;
  undefined2 *local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485201;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00403320(&local_14);
  local_8 = 0;
  DAT_0049773c = param_1;
  _DAT_00497740 = 0;
  wsprintfA((LPSTR)local_120,&DAT_0048b5cc,param_1 + 1,(int)this + param_1 * 0x32 + 0x78);
  bVar1 = FUN_00474b0f(*(HWND *)((int)this + 0xc),local_120,&DAT_0048b5ec,1);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    local_8 = 0xffffffff;
    FUN_00418f49(&local_14);
    uVar6 = 0;
  }
  else {
    FUN_0042b81b(0xe);
    *DAT_00496f60 = 5;
    uVar2 = FUN_004065d0(0x4a1b68);
    DAT_00496f60[1] = uVar2;
    uVar2 = FUN_0040b8b0(&DAT_004ac63c);
    DAT_00496f60[2] = uVar2;
    iVar3 = FUN_0040d28f(0x4b0770);
    DAT_00496f60[3] = (char)iVar3;
    if (DAT_00496f60[2] == '\x03') {
      uVar2 = FUN_0041c2d0(0x4b0770);
      DAT_00496f60[4] = uVar2;
    }
    else {
      uVar2 = FUN_0044f9a0(0x4ac63c);
      DAT_00496f60[4] = uVar2;
    }
    FUN_0047fc7d(DAT_00496f60 + 5,&DAT_004a1128);
    FUN_0047fc7d(DAT_00496f60 + 0x1b,&DAT_004b0758);
    local_18 = (undefined2 *)(DAT_00496f60 + 0x32);
    FUN_0040cf6a(&DAT_004b0770,(undefined1 *)local_18);
    local_18 = (undefined2 *)(DAT_00496f60 + 0x2da);
    local_18 = (undefined2 *)FUN_0040dc97(&DAT_004ac63c,(undefined1 *)local_18);
    local_124 = &DAT_0049cf68;
    for (local_12c = 0; local_12c < 0x80; local_12c = local_12c + 1) {
      local_18 = FUN_0042a766(local_124,local_18);
      local_124 = local_124 + 0x40;
    }
    local_18 = (undefined2 *)(DAT_00496f60 + 0x14dc);
    for (local_12c = 0; local_12c < 0x200; local_12c = local_12c + 1) {
      local_18 = (undefined2 *)FUN_00408f2e(&DAT_004a1b68 + local_12c * 0x48,(undefined1 *)local_18)
      ;
    }
    FUN_0041a995((char *)local_120,param_1,0);
    FUN_00418f5c(&local_14,local_120,2);
    local_1c = (int)local_18 - (int)DAT_00496f60;
    local_1c = FUN_0041927d(&local_14,DAT_00496f60,local_1c);
    FUN_004192c5(&local_14);
    FUN_0042b81b(0xe);
    FUN_0041a995((char *)local_120,param_1,1);
    FUN_00417c84(&DAT_00492f90,local_120);
    FUN_0041a995((char *)local_120,param_1,2);
    iVar3 = FUN_00418f5c(&local_14,local_120,1);
    if (iVar3 == 0) {
      pCVar4 = (LPCSTR)FUN_00418ed4(local_120);
      FUN_004190bb(&local_14,pCVar4);
    }
    bVar1 = FUN_0040b922();
    if (CONCAT31(extraout_var_00,bVar1) == 0) {
      pvVar5 = (LPCVOID)FUN_0041c370(0x492f90);
      local_1c = FUN_0041929a(&local_14,5,pvVar5,0x1e);
    }
    else {
      FUN_0044f5be(&DAT_004b3d08,&local_14);
    }
    FUN_004192c5(&local_14);
    FUN_0042b81b(0);
    FUN_00474b78(*(HWND *)((int)this + 0xc),&DAT_0048b5f4,0,1);
    local_8 = 0xffffffff;
    FUN_00418f49(&local_14);
    uVar6 = 1;
  }
  ExceptionList = local_10;
  return uVar6;
}

