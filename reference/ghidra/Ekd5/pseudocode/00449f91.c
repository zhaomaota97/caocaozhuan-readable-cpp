/* Ghidra pseudocode, not original source. Address: 00449f91 */

void __thiscall FUN_00449f91(void *this,byte param_1)

{
  undefined1 uVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  int local_128;
  int local_124;
  uint local_120;
  uint local_11c;
  uint local_118;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004855d2;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  uVar3 = FUN_0047fb13(8);
  local_11c = CONCAT31(local_11c._1_3_,(char)uVar3);
  local_120 = CONCAT31(local_120._1_3_,*(char *)((int)this + 4) + '\x01');
  uVar1 = FUN_0044a1d4((int)this);
  local_118 = CONCAT31(local_118._1_3_,uVar1);
  if (param_1 < 6) {
    *(byte *)((int)this + 4) = param_1;
  }
  else {
    if ((local_11c & 0xff) < (local_120 & 0xff)) {
      local_120 = CONCAT31(local_120._1_3_,(char)local_120 + -1);
    }
    else if ((local_120 & 0xff) < (local_11c & 0xff)) {
      local_120 = CONCAT31(local_120._1_3_,(char)local_120 + '\x01');
    }
    if ((local_120 & 0xff) == 0) {
      *(undefined1 *)((int)this + 4) = 5;
    }
    else if ((local_120 & 0xff) == 7) {
      *(undefined1 *)((int)this + 4) = 0;
    }
    else {
      *(char *)((int)this + 4) = (char)local_120 + -1;
    }
  }
  bVar2 = FUN_0044a1d4((int)this);
  if ((uint)bVar2 != (local_118 & 0xff)) {
    KillTimer(DAT_004b6a68,999);
    uVar5 = 0x44c00;
    iVar4 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    bVar2 = FUN_0044a1d4((int)this);
    FUN_004014f8(&DAT_004917b0,(uint *)s_MEFF_E5_0048bbf8,bVar2 + 0x34,iVar4,uVar5);
    local_128 = DAT_00486828 / 2;
    local_124 = DAT_0048682c / 2;
    FUN_004019a4(&DAT_004917b0,1,(int)&local_128);
    FUN_0047cae3(4);
    FUN_00401e5c(&DAT_004917b0,(void *)0x0);
    FUN_0047cae3(0);
    FUN_004016ab(&DAT_004917b0);
    FUN_00449ef0((int)this);
    SetTimer(DAT_004b6a68,999,500,(TIMERPROC)0x0);
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

