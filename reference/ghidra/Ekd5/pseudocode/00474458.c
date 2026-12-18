/* Ghidra pseudocode, not original source. Address: 00474458 */

undefined4 __thiscall FUN_00474458(void *this,int param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  
  cVar1 = CDAudioGetDriveLetter(*(undefined4 *)((int)this + 4));
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else {
    iVar3 = FUN_00474531((int)this);
    if (iVar3 != 0) {
      if (*(int *)((int)this + 0xc) == param_1) {
        return 1;
      }
      FUN_004744d4((int)this);
    }
    iVar3 = CDAudioPlayTrack(*(undefined4 *)((int)this + 4),param_1,param_2);
    if (iVar3 == 0) {
      uVar2 = 0;
    }
    else {
      *(int *)((int)this + 0xc) = param_1;
      uVar2 = 1;
    }
  }
  return uVar2;
}

