/* Ghidra pseudocode, not original source. Address: 0040a4a2 */

int __thiscall FUN_0040a4a2(void *this,int param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar2;
  
  if (*(int *)((int)this + 4) != 0) {
    if (((param_1 == 1) && (bVar1 = FUN_0040a778(this), CONCAT31(extraout_var,bVar1) != 0)) ||
       ((param_1 == 0 && (bVar1 = FUN_0040a778(this), CONCAT31(extraout_var_00,bVar1) == 0)))) {
      iVar2 = FUN_0040a363(this);
    }
    else {
      iVar2 = *(int *)((int)this + 4);
    }
    return iVar2;
  }
  return 0;
}

