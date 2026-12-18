/* Ghidra pseudocode, not original source. Address: 0043fd34 */

void __thiscall FUN_0043fd34(void *this,int param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  
  bVar1 = FUN_00425af0(this,8);
  if (param_1 != CONCAT31(extraout_var,bVar1)) {
    puVar2 = (undefined4 *)
             FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)((int)this + 4) * 0x6300 + 0x2400,0,4);
    iVar3 = FUN_0040e090(&DAT_004af490);
    FUN_0041ee53(0x30,0x60,(int)puVar2,iVar3);
    uVar5 = 0x1200;
    puVar4 = (undefined4 *)FUN_0040e090(&DAT_004af490);
    FUN_0047fcfd(puVar4,puVar2,uVar5);
    puVar2 = (undefined4 *)
             FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)((int)this + 4) * 0x6300 + 0x4800,0,4);
    iVar3 = FUN_0040e090(&DAT_004af490);
    FUN_0041ee53(0x30,0x30,(int)puVar2,iVar3);
    uVar5 = 0x900;
    puVar4 = (undefined4 *)FUN_0040e090(&DAT_004af490);
    FUN_0047fcfd(puVar4,puVar2,uVar5);
    if (param_1 == 0) {
      FUN_00406690(this,8);
    }
    else {
      FUN_00442718(this,8);
    }
  }
  return;
}

