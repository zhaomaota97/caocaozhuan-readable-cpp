/* Ghidra pseudocode, not original source. Address: 0043c738 */

char __thiscall FUN_0043c738(void *this,int param_1)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  undefined4 extraout_EDX;
  int iVar4;
  
  if (param_1 == 0) {
    iVar4 = 0;
    iVar3 = FUN_0045f670(this);
    bVar2 = FUN_0041def0(&DAT_004a1b68 + iVar3 * 0x48,iVar4);
    if (bVar2 < 0x33) {
      iVar4 = 0;
      iVar3 = FUN_0045f670(this);
      bVar2 = FUN_0041def0(&DAT_004a1b68 + iVar3 * 0x48,iVar4);
      cVar1 = FUN_0047fad0(0x3c,bVar2);
    }
    else {
      cVar1 = '\n';
    }
  }
  else {
    cVar1 = '\x14';
    iVar3 = FUN_0045f670(this);
    iVar3 = FUN_00407a09(&DAT_004a1b68 + iVar3 * 0x48,extraout_EDX,cVar1);
    if (iVar3 == 0) {
      iVar4 = 0;
      iVar3 = FUN_0045f670(this);
      cVar1 = FUN_0041def0(&DAT_004a1b68 + iVar3 * 0x48,iVar4);
    }
    else {
      cVar1 = 'd';
    }
  }
  return cVar1;
}

