/* Ghidra pseudocode, not original source. Address: 100074a0 */


undefined4 * __thiscall FUN_100074a0(void *this,undefined4 *param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  
  *(undefined1 *)((int)this + 0x14) = 0;
  *(undefined4 *)this = 0;
  *(undefined1 *)((int)this + 8) = 0;
  *(undefined1 *)((int)this + 0x1c) = 0;
  *(undefined1 *)((int)this + 0x24) = 0;
  puVar3 = PTR_DAT_1001e194;
  puVar2 = PTR_PTR_1001e190;
  if (param_1 != (undefined4 *)0x0) {
    uVar1 = param_1[1];
    *(undefined4 *)((int)this + 0xc) = *param_1;
    *(undefined1 *)((int)this + 0x14) = 1;
    *(undefined4 *)((int)this + 0x10) = uVar1;
    return this;
  }
  if (DAT_1001f42c == 0) {
    *(undefined1 *)((int)this + 0x14) = 1;
    *(undefined **)((int)this + 0x10) = puVar3;
    *(undefined **)((int)this + 0xc) = puVar2;
  }
  return this;
}

