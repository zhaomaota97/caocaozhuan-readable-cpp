/* Ghidra pseudocode, not original source. Address: 00468448 */

byte __thiscall FUN_00468448(void *this,byte *param_1)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  ushort *puVar4;
  int iVar5;
  
  bVar1 = FUN_0040d6e0(0x4b0770);
  if (bVar1 < 200) {
    bVar1 = FUN_0040d79c(&DAT_004b0770,*param_1,param_1[2],param_1[3]);
  }
  else {
    iVar5 = 0;
    puVar4 = (ushort *)&DAT_0048e708;
    uVar2 = FUN_0040d28f(0x4b0770);
    uVar3 = FUN_0045f670((undefined4 *)(&DAT_004aeb68 + (uVar2 & 0xff) * 0x28));
    FUN_0046d9a4(*(HWND *)((int)this + 0xc),uVar3,puVar4,iVar5);
    bVar1 = 200;
  }
  return bVar1;
}

