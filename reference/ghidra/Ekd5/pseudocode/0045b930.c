/* Ghidra pseudocode, not original source. Address: 0045b930 */

void __thiscall FUN_0045b930(void *this,byte param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_1 == 0xff) {
    *(undefined4 *)((int)this + 8) = 0x30;
    *(undefined4 *)((int)this + 0xc) = 0x30;
  }
  else {
    iVar1 = FUN_00451a4f(0x4b4250);
    iVar2 = FUN_00451a93(0x4b4250);
    *(uint *)((int)this + 8) = (iVar1 + (uint)param_1 * 0x30) - iVar2;
    iVar1 = FUN_00451a60(0x4b4250);
    iVar2 = FUN_00451aa4(0x4b4250);
    *(uint *)((int)this + 0xc) = (iVar1 + (param_2 & 0xff) * 0x30) - iVar2;
  }
  return;
}

