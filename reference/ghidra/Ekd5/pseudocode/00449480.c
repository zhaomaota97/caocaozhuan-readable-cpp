/* Ghidra pseudocode, not original source. Address: 00449480 */

void __thiscall FUN_00449480(void *this,int param_1,ushort *param_2,char param_3)

{
  int iVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  byte *pbVar4;
  char cVar5;
  
  if (*(int *)this != 0) {
    iVar1 = (int)this + (uint)(param_1 != 0) * 0x2c + 4;
    *(bool *)(iVar1 + 0xc) = param_1 != 0;
    pbVar2 = (byte *)FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(iVar1 + 0xd) * 0x6300 + 0x4800,0,4);
    puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
    pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_00430a76(pbVar2,(int)puVar3,0x30,0x30);
    FUN_0047d1f1(4,0x12,0);
    for (cVar5 = '\x10'; cVar5 != '\0'; cVar5 = cVar5 + -1) {
      FUN_0047fcfd(puVar3,(undefined4 *)pbVar4,0x2400);
      FUN_004303c0(pbVar4,0x60,0x60,cVar5 - 1);
      FUN_00443c1d(this,*(byte **)(iVar1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar4,
                   iVar1);
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
    }
    FUN_00403340(&DAT_004b1b18,5);
    FUN_0042c4e0();
    if (param_3 != '\0') {
      FUN_00448524(this,param_1,param_3);
    }
    FUN_004431af(this,param_1,param_2,1);
  }
  return;
}

