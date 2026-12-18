/* Ghidra pseudocode, not original source. Address: 004708f1 */

undefined4 __thiscall FUN_004708f1(void *this,undefined4 param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  int local_34 [2];
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  tagRECT local_14;
  
  GetWindowRect(*(HWND *)((int)this + 4),&local_14);
  local_24 = local_14.right - local_14.left;
  local_20 = local_14.bottom - local_14.top;
  GetClientRect(*(HWND *)((int)this + 4),&local_14);
  local_24 = local_24 - (local_14.right - local_14.left);
  local_20 = local_20 - (local_14.bottom - local_14.top);
  piVar3 = FUN_00470431((void *)((int)this + 0x1c),local_34);
  iVar1 = *piVar3;
  iVar2 = piVar3[1];
  if ((iVar1 == 0) || (iVar2 == 0)) {
    uVar4 = 0;
  }
  else {
    local_28 = ((param_2[2] - *param_2) - local_24) % iVar1;
    local_2c = ((param_2[3] - param_2[1]) - local_20) % iVar2;
    if (((param_2[2] - *param_2) - local_24) / iVar1 == 0) {
      local_28 = local_28 - iVar1;
    }
    if (((param_2[3] - param_2[1]) - local_20) / iVar2 == 0) {
      local_2c = local_2c - iVar2;
    }
    switch(param_1) {
    case 1:
      *param_2 = *param_2 + local_28;
      break;
    case 2:
      param_2[2] = param_2[2] - local_28;
      break;
    case 3:
      param_2[1] = param_2[1] + local_2c;
      break;
    case 4:
      param_2[1] = param_2[1] + local_2c;
      *param_2 = *param_2 + local_28;
      break;
    case 5:
      param_2[1] = param_2[1] + local_2c;
      param_2[2] = param_2[2] - local_28;
      break;
    case 6:
      param_2[3] = param_2[3] - local_2c;
      break;
    case 7:
      *param_2 = *param_2 + local_28;
      param_2[3] = param_2[3] - local_2c;
      break;
    case 8:
      param_2[2] = param_2[2] - local_28;
      param_2[3] = param_2[3] - local_2c;
      break;
    default:
      return 0;
    }
    uVar4 = 1;
  }
  return uVar4;
}

