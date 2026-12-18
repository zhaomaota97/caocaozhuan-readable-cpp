/* Ghidra pseudocode, not original source. Address: 0046a89e */

void __thiscall FUN_0046a89e(void *this,byte param_1)

{
  undefined1 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined1 uVar4;
  
  if (param_1 < 3) {
    uVar2 = FUN_004065f0(*(void **)((int)this + 0x20),CONCAT31((int3)((uint)this >> 8),param_1));
    if ((uVar2 & 0xff) != 0xff) {
      uVar3 = FUN_00409680(*(void **)((int)this + 0x20),(uint)param_1);
      uVar4 = (undefined1)uVar3;
      uVar3 = FUN_004095e0(*(void **)((int)this + 0x20),
                           CONCAT31((int3)((uint)extraout_EDX >> 8),param_1));
      uVar1 = (undefined1)uVar3;
      uVar2 = FUN_004065f0(*(void **)((int)this + 0x20),
                           CONCAT31((int3)((uint)extraout_ECX >> 8),param_1));
      FUN_0040bef7(*(HWND *)((int)this + 4),uVar2 & 0xff,uVar1,uVar4);
    }
  }
  return;
}

