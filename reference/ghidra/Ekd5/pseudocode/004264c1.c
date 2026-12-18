/* Ghidra pseudocode, not original source. Address: 004264c1 */

int __thiscall FUN_004264c1(void *this,HWND param_1)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  tagRECT local_18;
  HWND local_8;
  
  FUN_0047eac4();
  local_8 = GetActiveWindow();
  if (param_1 == local_8) {
    if (*(HWND *)((int)this + 4) == local_8) {
      FUN_004261dd(this,param_1);
      GetClientRect(param_1,&local_18);
      if ((((*(int *)((int)this + 0x18) < local_18.left) ||
           (*(int *)((int)this + 0x1c) < local_18.top)) ||
          (local_18.right < *(int *)((int)this + 0x18))) ||
         (local_18.bottom < *(int *)((int)this + 0x1c))) {
        iVar3 = (int)this + 0x20;
      }
      else {
        FUN_0047eac4();
        bVar1 = FUN_00426317((int)this);
        bVar2 = FUN_00426351((int)this);
        if (CONCAT31(extraout_var,bVar1) == 0 && CONCAT31(extraout_var_00,bVar2) == 0) {
          bVar1 = FUN_0042638b((int)this);
          bVar2 = FUN_004263a8((int)this);
          if (CONCAT31(extraout_var_01,bVar1) == 0 && CONCAT31(extraout_var_02,bVar2) == 0) {
            iVar3 = (int)this + 0x20;
          }
          else {
            iVar3 = FUN_004261dd(this,param_1);
          }
        }
        else {
          iVar3 = FUN_004261dd(this,param_1);
        }
      }
    }
    else {
      iVar3 = (int)this + 0x20;
    }
  }
  else {
    iVar3 = (int)this + 0x20;
  }
  return iVar3;
}

