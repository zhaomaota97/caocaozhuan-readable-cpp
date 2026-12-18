/* Ghidra pseudocode, not original source. Address: 0044eec5 */

undefined1 __thiscall FUN_0044eec5(void *this,int param_1)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  
  while( true ) {
    if (*(char *)((int)this + 1) != '\0') goto LAB_0044f03f;
    if (*(byte *)((int)this + 3) <= *(byte *)((int)this + 2)) break;
    DAT_004b4238 = 0;
    if (((*(char *)((int)this + 1) == '\0') && (param_1 == 0)) && (*(char *)((int)this + 2) != '\0')
       ) {
      FUN_00449f91(this,0xff);
    }
    if (*(char *)((int)this + 1) == '\0') {
      FUN_0044ed93(this,param_1);
      param_1 = 0;
      if (*(char *)((int)this + 1) == '\x05') {
        FUN_0044a421((int)this);
        FUN_00479bf1();
        FUN_00476176(&DAT_004b6bc0,0);
        FUN_0041e5c2();
        FUN_0047b4f7();
        FUN_004764b8();
        return *(undefined1 *)((int)this + 1);
      }
    }
    *(char *)((int)this + 2) = *(char *)((int)this + 2) + '\x01';
  }
  FUN_0042f699(2);
  bVar1 = false;
  for (bVar2 = 0; bVar2 < 0x23; bVar2 = bVar2 + 1) {
    iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
    if (iVar4 == 0) {
      FUN_00441744(&DAT_004b2c50 + (uint)bVar2 * 0x24,0,0);
      bVar1 = true;
    }
  }
  if ((!bVar1) && (cVar3 = FUN_00418c90(0x4b2c50), cVar3 == '\x02')) {
    FUN_00441744(&DAT_004b2c50,0,0);
  }
  *(undefined1 *)((int)this + 1) = 3;
LAB_0044f03f:
  FUN_0044ebfd((int)this);
  return *(undefined1 *)((int)this + 1);
}

