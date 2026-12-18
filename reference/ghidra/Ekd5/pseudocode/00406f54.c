/* Ghidra pseudocode, not original source. Address: 00406f54 */

void __thiscall FUN_00406f54(void *this,undefined1 param_1,uint param_2)

{
  undefined1 local_28;
  uint local_24;
  undefined1 local_20;
  undefined1 local_1c;
  undefined1 local_18;
  undefined1 local_14;
  undefined1 local_10;
  
  local_10 = (undefined1)param_2;
  switch(param_1) {
  case 0:
    if (0xfe < param_2) {
      local_10 = 0xff;
    }
    *(undefined1 *)((int)this + 0x15) = local_10;
    break;
  case 1:
    local_14 = local_10;
    if (0xfe < param_2) {
      local_14 = 0xff;
    }
    *(undefined1 *)((int)this + 0x16) = local_14;
    break;
  case 2:
    local_18 = local_10;
    if (0xfe < param_2) {
      local_18 = 0xff;
    }
    *(undefined1 *)((int)this + 0x17) = local_18;
    break;
  case 3:
    local_1c = local_10;
    if (0xfe < param_2) {
      local_1c = 0xff;
    }
    *(undefined1 *)((int)this + 0x18) = local_1c;
    break;
  case 4:
    local_20 = local_10;
    if (0xfe < param_2) {
      local_20 = 0xff;
    }
    *(undefined1 *)((int)this + 0x19) = local_20;
    break;
  case 5:
    if (param_2 < 500) {
      local_24 = param_2;
    }
    else {
      local_24 = 500;
    }
    *(uint *)((int)this + 0x1c) = local_24;
    break;
  case 6:
    local_28 = local_10;
    if (0xf9 < param_2) {
      local_28 = 0xfa;
    }
    *(undefined1 *)((int)this + 0x20) = local_28;
  }
  return;
}

