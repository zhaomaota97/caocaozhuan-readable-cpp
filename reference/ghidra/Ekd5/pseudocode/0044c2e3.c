/* Ghidra pseudocode, not original source. Address: 0044c2e3 */

void __thiscall FUN_0044c2e3(void *this,byte param_1)

{
  undefined4 uVar1;
  
  *(byte *)this = param_1;
  DAT_0048e1f2 = *(byte *)this / 10 + 0x30;
  DAT_0048e1f3 = *(byte *)this % 10 + 0x30;
  uVar1 = FUN_0040e090(&DAT_004ae4a8);
  FUN_0047c5b4(&DAT_004b7558,&DAT_0048e1f0,uVar1);
  DAT_0048baec = (uint)param_1;
  return;
}

