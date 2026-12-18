/* Ghidra pseudocode, not original source. Address: 004105a8 */

undefined4 __thiscall FUN_004105a8(void *this,int param_1)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  undefined2 uVar4;
  int iVar5;
  uint uVar6;
  int local_2c;
  int local_8;
  
  bVar1 = true;
  bVar2 = false;
  bVar3 = false;
  if (*(int *)((int)this + 0x14) <= param_1) {
    *(undefined4 *)((int)this + 0x14) = 0xffffffff;
    goto LAB_004105ee;
  }
  local_8 = 1;
LAB_004106ab:
  if (((local_8 == 6) && (!bVar1)) || (local_8 == 1)) {
    local_2c = 1;
  }
  else {
    local_2c = 0;
  }
  iVar5 = FUN_0041084e(this,local_2c,param_1 + 1);
  switch(iVar5) {
  case 0:
    break;
  case 1:
    return 1;
  case 2:
    return 2;
  case 3:
    return 3;
  case 4:
    return 4;
  case 5:
    return 5;
  default:
    return 1;
  }
  do {
    if (local_8 == 3) {
      if ((bVar2) || ((param_1 == 0 && (iVar5 = FUN_00410990((int)this), iVar5 == 1)))) {
        *(int *)((int)this + 4) = *(int *)((int)this + 4) + 1;
        *(undefined4 *)((int)this + 8) = 0;
        uVar6 = FUN_0040fc87((int)this);
        if ((int)uVar6 <= *(int *)((int)this + 4)) {
          *(undefined4 *)((int)this + 0x28) = 0;
          return 4;
        }
        return 3;
      }
      uVar6 = FUN_0040fc87((int)this);
      if ((int)uVar6 <= *(int *)((int)this + 4)) {
        *(undefined4 *)((int)this + 0x28) = 0;
        return 4;
      }
      if (bVar3) {
        *(undefined4 *)((int)this + 0x28) = 0;
        return 4;
      }
      return 0;
    }
LAB_004105ee:
    if (*(int *)((int)this + 0x34) != 0) {
      FUN_0040fce2((int)this);
    }
    uVar4 = (**(code **)(*(int *)this + 0x10))();
    local_8 = (**(code **)(*(int *)this + 8))();
    switch(local_8) {
    case 0:
      break;
    case 1:
      break;
    case 2:
      *(undefined2 *)((int)this + 0x10) = uVar4;
      *(int *)((int)this + 0x14) = param_1;
      return 2;
    case 3:
      break;
    case 4:
      goto switchD_00410633_caseD_4;
    case 5:
      return 1;
    default:
      return 1;
    case 7:
      bVar2 = true;
      break;
    case 8:
      return 5;
    case 9:
      bVar3 = true;
    }
  } while( true );
switchD_00410633_caseD_4:
  local_8 = (**(code **)(*(int *)this + 8))();
  if (local_8 == 0) {
    bVar1 = false;
  }
  else if (local_8 == 1) {
    bVar1 = true;
  }
  else if (local_8 == 5) {
    return 1;
  }
  goto LAB_004106ab;
}

