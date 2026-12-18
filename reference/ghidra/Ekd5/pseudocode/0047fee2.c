/* Ghidra pseudocode, not original source. Address: 0047fee2 */

int __cdecl
FUN_0047fee2(undefined *param_1,uint param_2,uint param_3,int param_4,int param_5,uint param_6,
            int param_7)

{
  char cVar1;
  int iVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar3;
  undefined3 extraout_var_01;
  int iVar4;
  int unaff_EBP;
  byte bVar5;
  byte local_24 [12];
  uint local_18;
  uint local_14;
  int local_10;
  int local_c;
  int local_5;
  undefined1 uStack_1;
  
  uStack_1 = (undefined1)((uint)unaff_EBP >> 0x18);
  local_5 = unaff_EBP << 8;
  local_c = 0;
  if ((param_3 & 2) != 0) {
    local_5 = CONCAT31((int3)unaff_EBP,0x2b);
  }
  if ((param_3 & 8) != 0) {
    local_5 = CONCAT31(local_5._1_3_,0x20);
  }
  if ((param_3 & 0x10) != 0) {
    local_5 = CONCAT31(local_5._1_3_,0x30);
  }
  if ((param_3 & 0x40) != 0) {
    local_5 = CONCAT31(local_5._1_3_,0x2d);
  }
  FUN_0047fbf4(param_2,local_24,param_6);
  if (((0x60 < local_24[0]) && (local_24[0] < 0x67)) && (param_7 == 0)) {
    local_24[0] = local_24[0] - 0x20;
  }
  iVar2 = FUN_0047fc5a((char *)local_24);
  iVar4 = iVar2;
  if (iVar2 <= param_5) {
    iVar4 = param_5;
  }
  iVar4 = param_4 - (((param_3 & 0x20) >> 5) + (uint)((char)local_5 != '\0') + iVar4);
  bVar5 = (byte)param_3;
  if ((param_3 & 1) == 0) {
    local_14 = param_3 & 4;
    if (local_14 != 0) {
      cVar1 = FUN_0047fe77(param_1,(char)local_5,bVar5,param_7);
      local_c = CONCAT31(extraout_var_00,cVar1);
    }
    local_18 = param_3 & 0x80;
    local_10 = iVar4;
    if (local_18 != 0) {
      local_10 = iVar4 / 2;
    }
    iVar3 = FUN_0047feb5(param_1,local_10,(-(local_14 == 0) & 0xf0U) + 0x30);
    local_c = local_c + iVar3;
    if (local_14 == 0) {
      cVar1 = FUN_0047fe77(param_1,(char)local_5,bVar5,param_7);
      local_c = local_c + CONCAT31(extraout_var_01,cVar1);
    }
    iVar2 = FUN_0047fe3c(param_1,(char *)local_24,param_5 - iVar2);
    local_c = local_c + iVar2;
    if (local_18 == 0) {
      return local_c;
    }
    iVar4 = iVar4 - local_10;
  }
  else {
    cVar1 = FUN_0047fe77(param_1,(char)local_5,bVar5,param_7);
    local_c = CONCAT31(extraout_var,cVar1);
    iVar2 = FUN_0047fe3c(param_1,(char *)local_24,param_5 - iVar2);
    local_c = local_c + iVar2;
  }
  iVar4 = FUN_0047feb5(param_1,iVar4,0x20);
  return local_c + iVar4;
}

