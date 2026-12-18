/* Ghidra pseudocode, not original source. Address: 00470df3 */

void __thiscall FUN_00470df3(void *this,undefined4 param_1,short param_2)

{
  int local_8;
  
  local_8 = GetScrollPos(*(HWND *)((int)this + 4),1);
  switch(param_1) {
  case 0:
  case 6:
    local_8 = local_8 + -1;
    break;
  case 1:
  case 7:
    local_8 = local_8 + 1;
    break;
  case 2:
    local_8 = local_8 - *(int *)((int)this + 0x10);
    break;
  case 3:
    local_8 = local_8 + *(int *)((int)this + 0x10);
    break;
  default:
    return;
  case 5:
    local_8 = (int)param_2;
  }
  FUN_00470c62(this,local_8);
  return;
}

