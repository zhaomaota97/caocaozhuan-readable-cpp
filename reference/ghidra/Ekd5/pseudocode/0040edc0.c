/* Ghidra pseudocode, not original source. Address: 0040edc0 */

undefined4 __thiscall FUN_0040edc0(void *this,byte param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iStack00000008;
  int local_30;
  uint local_2c;
  byte local_23;
  byte local_22;
  byte local_21;
  uint local_8;
  
  iStack00000008 = *(int *)((int)this + 0x38);
  switch(*(undefined4 *)((int)this + 0x3c)) {
  case 1:
    switch(param_1) {
    case 0x3d:
      *(undefined4 *)((int)this + 0x3c) = 2;
      break;
    case 0x42:
      *(undefined4 *)((int)this + 0x3c) = 8;
      break;
    case 0x43:
      *(undefined4 *)((int)this + 0x3c) = 4;
      break;
    case 0x46:
      *(undefined4 *)((int)this + 0x3c) = 9;
      break;
    case 0x47:
      *(undefined4 *)((int)this + 0x3c) = 10;
      break;
    case 0x4d:
      *(undefined4 *)((int)this + 0x3c) = 6;
      break;
    case 0x52:
      *(undefined4 *)((int)this + 0x3c) = 5;
      break;
    case 0x57:
      FUN_0042c540(1);
      goto LAB_0040eece;
    }
    return 0;
  case 2:
    FUN_0040eb97(this,(uint)param_1 * 8 + -0x100);
    *(undefined4 *)((int)this + 0x3c) = 3;
    return 0;
  case 3:
    FUN_0040eb54(this,param_1 - 0x20);
    break;
  case 4:
    iVar1 = FUN_0040fac0(param_1);
    if (iVar1 == 0) {
      local_21 = FUN_0040fb00(param_1);
      local_21 = local_21 - 0x37;
    }
    else {
      local_21 = param_1 - 0x30;
    }
    FUN_0040ec84(this,local_21);
    break;
  case 5:
    FUN_0040ebfc(this,param_1 - 0x20);
    break;
  case 6:
    FUN_0040ed36(this,param_1 - 0x30);
    break;
  default:
    if (*(char *)((int)this + 0x25) == '\0') {
      if (((iStack00000008 != 2) && (0x7f < param_1)) && (param_1 != 0xff)) {
        *(byte *)((int)this + 0x25) = param_1;
        return 0;
      }
      if (param_1 == 0x1b) {
        *(undefined4 *)((int)this + 0x3c) = 1;
        return 0;
      }
      if (param_1 < 0x20) {
        if (param_1 == 10) {
          FUN_0040ec3f((int)this);
          return 0;
        }
        if (param_1 != 0xd) {
          return 0;
        }
        *(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 0x1c);
        return 0;
      }
      local_8 = (uint)param_1;
    }
    else {
      local_8 = (uint)*(byte *)((int)this + 0x25) * 0x100 + (uint)param_1;
      *(undefined1 *)((int)this + 0x25) = 0;
    }
    if (local_8 < 0x200) {
      local_2c = *(uint *)((int)this + 0x10);
    }
    else {
      local_2c = *(int *)((int)this + 0x10) - 1;
    }
    if ((local_2c < *(uint *)((int)this + 4)) &&
       (((*(int *)((int)this + 0x10) == 0x9f || (local_8 < 0x2122)) || (0x2125 < local_8)))) {
      FUN_0040ec3f((int)this);
    }
    uVar2 = FUN_0040f548(this,*(int *)((int)this + 4),*(int *)((int)this + 8),local_8,iStack00000008
                        );
    if ((*(byte *)this & 0x20) != 0) {
      *(uint *)((int)this + 8) =
           *(int *)((int)this + 8) +
           (uint)*(byte *)((int)this + 0x24) + (-(uint)((*(byte *)this & 0xc0) != 0) & 0x10);
      if (*(uint *)((int)this + 8) <= *(uint *)((int)this + 0x18)) {
        return uVar2;
      }
      *(undefined4 *)((int)this + 8) = 0;
      return uVar2;
    }
    if (iStack00000008 == 1) {
      local_30 = 4;
    }
    else {
      local_30 = (2 - (uint)(local_8 < 0x200)) * (((*(byte *)this & 0x40) != 0) + 1);
    }
    *(int *)((int)this + 4) = *(int *)((int)this + 4) + local_30;
    return uVar2;
  case 8:
    iVar1 = FUN_0040fac0(param_1);
    if (iVar1 == 0) {
      local_22 = FUN_0040fb00(param_1);
      local_22 = local_22 - 0x37;
    }
    else {
      local_22 = param_1 - 0x30;
    }
    FUN_0040ecbc(this,local_22);
    break;
  case 9:
    iVar1 = FUN_0040fac0(param_1);
    if (iVar1 == 0) {
      local_23 = FUN_0040fb00(param_1);
      local_23 = local_23 - 0x37;
    }
    else {
      local_23 = param_1 - 0x30;
    }
    FUN_0040ecf4(this,(uint)local_23);
    break;
  case 10:
    FUN_0040ed0a(this,param_1 - 0x30);
  }
LAB_0040eece:
  *(undefined4 *)((int)this + 0x3c) = 0;
  return 0;
}

