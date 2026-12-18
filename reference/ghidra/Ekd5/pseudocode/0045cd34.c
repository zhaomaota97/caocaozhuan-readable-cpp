/* Ghidra pseudocode, not original source. Address: 0045cd34 */

void __thiscall FUN_0045cd34(void *this,uint param_1)

{
  byte *pbVar1;
  HGLOBAL pvVar2;
  byte *pbVar3;
  
  FUN_0047cae3(8);
  FUN_0041e5db();
  pbVar1 = (byte *)FUN_0045d3f4(param_1);
  pvVar2 = (HGLOBAL)FUN_0045d415(param_1);
  FUN_0047d1f1(0,0x1f,0);
  pbVar3 = (byte *)FUN_0047fa40((void *)((int)this + 0x60),param_1 * 0x900,0,4);
  FUN_0047e09b(pbVar1,pvVar2,0x30,0x30,pbVar3);
  FUN_0047d1f1(4,0x1f,0);
  pbVar3 = (byte *)FUN_0047fa40((void *)((int)this + 0x38),
                                (uint)*(byte *)((int)this + param_1 + 0x28) * 0x900,0,4);
  FUN_0047e09b(pbVar1,pvVar2,0x30,0x30,pbVar3);
  FUN_0047d1f1(0,0x1f,0);
  FUN_0041e5f6();
  FUN_0047cae3(0);
  return;
}

