/* Ghidra pseudocode, not original source. Address: 004014f8 */

undefined4 __thiscall
FUN_004014f8(void *this,uint *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  undefined3 extraout_var;
  DWORD DVar2;
  undefined4 uVar3;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484eff;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004016ab(this);
  *(undefined4 *)((int)this + 0x298) = param_3;
  *(undefined4 *)((int)this + 0x29c) = param_4;
  FUN_004032b0(local_114);
  local_8 = 0;
  bVar1 = FUN_0041fb35(local_114,param_1);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    local_8 = 0xffffffff;
    FUN_004032d0(local_114);
    uVar3 = 0;
  }
  else {
    DVar2 = FUN_0041fc89(local_114,param_2 & 0xff,*(undefined1 **)((int)this + 0x298));
    *(DWORD *)((int)this + 0x2a0) = *(int *)((int)this + 0x2a0) + DVar2;
    FUN_004192c5(local_114);
    FUN_00401000(this,*(undefined4 **)((int)this + 0x298));
    *(uint *)((int)this + 4) = *(uint *)((int)this + 4) / 0x32;
    *(int *)((int)this + 0xfd0) = *(int *)((int)this + 0x298) + *(int *)((int)this + 0x2a0);
    *(int *)((int)this + 0x2a0) =
         *(int *)((int)this + 0x2a0) + *(int *)((int)this + 8) * *(int *)((int)this + 0xc);
    uVar3 = *(undefined4 *)((int)this + 0x2a0);
    local_8 = 0xffffffff;
    FUN_004032d0(local_114);
  }
  ExceptionList = local_10;
  return uVar3;
}

