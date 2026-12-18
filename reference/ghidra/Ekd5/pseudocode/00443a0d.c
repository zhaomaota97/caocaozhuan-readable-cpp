/* Ghidra pseudocode, not original source. Address: 00443a0d */

void __thiscall FUN_00443a0d(void *this,int param_1,int param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  char *pcVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  
  puVar1 = (undefined4 *)((int)this + (uint)(param_1 != 0) * 0x2c + 4);
  FUN_0047d1f1(4,0x1f,0);
  FUN_0041e5db();
  uVar2 = FUN_004075a7((ushort *)*puVar1);
  FUN_0041e8e1((byte *)puVar1[4],(HGLOBAL)puVar1[5],uVar2);
  if (param_2 != 0) {
    pcVar3 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
    FUN_0047e251(puVar1[4],puVar1[5],0x40,0x50,pcVar3);
    iVar6 = 0x50;
    iVar5 = 0x40;
    pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
    FUN_0043087a(pbVar4,iVar5,iVar6);
    pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
    FUN_0047e09b((byte *)puVar1[4],(HGLOBAL)puVar1[5],0x40,0x50,pbVar4);
  }
  FUN_0041e5f6();
  return;
}

