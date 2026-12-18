/* Ghidra pseudocode, not original source. Address: 00468cdc */

undefined4 __thiscall FUN_00468cdc(void *this,byte param_1)

{
  byte bVar1;
  undefined4 in_EAX;
  uint uVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined1 local_c [2];
  undefined1 local_a;
  undefined1 local_9;
  
  uVar2 = FUN_004065f0(*(void **)((int)this + 0x20),CONCAT31((int3)((uint)in_EAX >> 8),param_1));
  if ((uVar2 & 0xff) != 0xff) {
    uVar3 = FUN_004065f0(*(void **)((int)this + 0x20),
                         CONCAT31((int3)((uint)extraout_EDX >> 8),param_1));
    local_c[0] = (undefined1)uVar3;
    uVar3 = FUN_004095e0(*(void **)((int)this + 0x20),
                         CONCAT31((int3)((uint)extraout_ECX >> 8),param_1));
    local_a = (undefined1)uVar3;
    uVar3 = FUN_00409680(*(void **)((int)this + 0x20),CONCAT31((int3)((uint)uVar3 >> 8),param_1));
    local_9 = (undefined1)uVar3;
    bVar1 = (**(code **)(**(int **)((int)this + 0x24) + 0x58))(local_c);
    if (199 < bVar1) {
      return 0;
    }
    FUN_00407d78(*(void **)((int)this + 0x20),(uint)param_1,0xff,0,0);
  }
  return 1;
}

