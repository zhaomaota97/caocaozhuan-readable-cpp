/* Ghidra pseudocode, not original source. Address: 004263c5 */

undefined4 __thiscall FUN_004263c5(void *this,HWND param_1)

{
  bool bVar1;
  undefined4 uVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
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
        uVar2 = 0;
      }
      else {
        bVar1 = FUN_00426317((int)this);
        if (CONCAT31(extraout_var,bVar1) == 0) {
          bVar1 = FUN_00426351((int)this);
          if (CONCAT31(extraout_var_00,bVar1) == 0) {
            bVar1 = FUN_0042638b((int)this);
            if (CONCAT31(extraout_var_01,bVar1) == 0) {
              bVar1 = FUN_004263a8((int)this);
              if (CONCAT31(extraout_var_02,bVar1) == 0) {
                bVar1 = FUN_00426334((int)this);
                if (CONCAT31(extraout_var_03,bVar1) == 0) {
                  bVar1 = FUN_0042636e((int)this);
                  if (CONCAT31(extraout_var_04,bVar1) == 0) {
                    uVar2 = 0;
                  }
                  else {
                    uVar2 = 4;
                  }
                }
                else {
                  uVar2 = 3;
                }
              }
              else {
                uVar2 = 6;
              }
            }
            else {
              uVar2 = 5;
            }
          }
          else {
            uVar2 = 2;
          }
        }
        else {
          uVar2 = 1;
        }
      }
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

