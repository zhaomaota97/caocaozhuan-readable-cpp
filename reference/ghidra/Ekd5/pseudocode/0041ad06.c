/* Ghidra pseudocode, not original source. Address: 0041ad06 */

undefined4 __thiscall FUN_0041ad06(void *this,uint param_1)

{
  bool bVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  int iVar4;
  undefined4 *puVar5;
  undefined3 extraout_var_00;
  LPCSTR pCVar6;
  uint uVar7;
  uint local_12c;
  undefined *local_128;
  uint local_120 [65];
  undefined4 local_1c;
  byte *local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004851ee;
  local_10 = ExceptionList;
  if (((int)param_1 < 0) || (9 < (int)param_1)) {
    uVar3 = 0;
  }
  else {
    ExceptionList = &local_10;
    FUN_00403320(&local_14);
    local_8 = 0;
    wsprintfA((LPSTR)local_120,&DAT_0048b590,param_1 + 1,(int)this + param_1 * 0x32 + 0x78);
    bVar1 = FUN_00474b0f(*(HWND *)((int)this + 0xc),local_120,&DAT_0048b5b0,1);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      local_8 = 0xffffffff;
      FUN_00418f49(&local_14);
      uVar3 = 0;
    }
    else {
      FUN_0041a995((char *)local_120,param_1,0);
      iVar4 = FUN_00418f5c(&local_14,local_120,0);
      if (iVar4 == 0) {
        local_8 = 0xffffffff;
        FUN_00418f49(&local_14);
        uVar3 = 0;
      }
      else {
        FUN_00419167(&local_14,DAT_00496f60,0x23);
        FUN_004192c5(&local_14);
        if (*DAT_00496f60 == '\0') {
          local_8 = 0xffffffff;
          FUN_00418f49(&local_14);
          uVar3 = 0;
        }
        else if (*DAT_00496f60 == '\x05') {
          FUN_00426c32();
          FUN_00418f5c(&local_14,local_120,0);
          local_1c = FUN_00419167(&local_14,DAT_00496f60,0x56dc);
          FUN_004192c5(&local_14);
          uVar7 = 0x5000;
          puVar5 = (undefined4 *)FUN_0040e090(&DAT_004af490);
          FUN_0047fcfd((undefined4 *)DAT_00496f60,puVar5,uVar7);
          FUN_0047fc7d(&DAT_004a1128,DAT_00496f60 + 5);
          FUN_0047fc7d(&DAT_004b0758,DAT_00496f60 + 0x1b);
          FUN_0040cc65(&DAT_004b0770,(byte *)(DAT_00496f60 + 0x32));
          DAT_0048bae4 = 0xffff;
          local_18 = (byte *)(DAT_00496f60 + 0x2da);
          FUN_0040dc60(&DAT_004ac63c,local_18);
          local_18 = local_18 + 2;
          local_128 = &DAT_0049cf68;
          for (local_12c = 0; local_12c < 0x80; local_12c = local_12c + 1) {
            FUN_0042a5c3(local_128,(undefined2 *)local_18);
            local_128 = local_128 + 0x40;
            local_18 = local_18 + 0x24;
          }
          local_18 = (byte *)(DAT_00496f60 + 0x14dc);
          for (local_12c = 0; local_12c < 0x200; local_12c = local_12c + 1) {
            local_18 = FUN_00409188(&DAT_004a1b68 + local_12c * 0x48,local_18);
          }
          FUN_0042b81b(0xe);
          FUN_0041a995((char *)local_120,param_1,1);
          FUN_00417a54(&DAT_00492f90,local_120);
          DAT_004aab94 = 1;
          DAT_0048b4c8 = 1;
          DAT_004abf9c = DAT_004abf9c | 8;
          DAT_00497738 = 0;
          bVar1 = FUN_0040b922();
          if (CONCAT31(extraout_var_00,bVar1) == 0) {
            FUN_00474619(0x4b69b8);
            bVar2 = FUN_0041c2b0(0x4b0770);
            FUN_004745fe(&DAT_004b69b8,(uint)bVar2);
            DAT_0048baec = 0xff;
            FUN_0047650f(&DAT_004a1128);
          }
          else {
            FUN_0041a995((char *)local_120,param_1,2);
            iVar4 = FUN_00418f5c(&local_14,local_120,2);
            if (iVar4 == 0) {
              pCVar6 = (LPCSTR)FUN_00418ed4(local_120);
              FUN_004190bb(&local_14,pCVar6);
            }
            FUN_0044f6e6(&DAT_004b3d08,&local_14);
            FUN_004192c5(&local_14);
            DAT_00497738 = 1;
            DAT_0048baec = 0xff;
          }
          local_8 = 0xffffffff;
          FUN_00418f49(&local_14);
          uVar3 = 1;
        }
        else {
          FUN_00474b78(*(HWND *)((int)this + 0xc),&DAT_0048b5b8,0,1);
          local_8 = 0xffffffff;
          FUN_00418f49(&local_14);
          uVar3 = 0;
        }
      }
    }
  }
  ExceptionList = local_10;
  return uVar3;
}

