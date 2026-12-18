/* Ghidra pseudocode, not original source. Address: 00454cef */

void __thiscall FUN_00454cef(void *this,uint param_1,uint param_2)

{
  undefined1 local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_14;
  undefined4 local_10;
  
  local_14 = *(int *)((int)this + 4) / 0x30 & 0xff;
  local_10 = *(int *)((int)this + 8) / 0x30 & 0xff;
  FUN_0045461c(this);
  while ((local_14 != (param_1 & 0xff) || (local_10 != (param_2 & 0xff)))) {
    if ((int)(local_14 - (param_1 & 0xff)) < 0) {
      local_24 = -(local_14 - (param_1 & 0xff));
    }
    else {
      local_24 = local_14 - (param_1 & 0xff);
    }
    if ((int)(local_10 - (param_2 & 0xff)) < 0) {
      local_28 = -(local_10 - (param_2 & 0xff));
    }
    else {
      local_28 = local_10 - (param_2 & 0xff);
    }
    if (((int)(local_24 & 0xff) >> 2) + 1U < 5) {
      local_2c = (char)((int)(local_24 & 0xff) >> 2) + '\x01';
    }
    else {
      local_2c = '\x04';
    }
    if (((int)(local_28 & 0xff) >> 2) + 1U < 5) {
      local_30 = (char)((int)(local_28 & 0xff) >> 2) + '\x01';
    }
    else {
      local_30 = '\x04';
    }
    if (local_14 < (param_1 & 0xff)) {
      local_14 = (uint)(byte)((char)local_14 + local_2c);
    }
    if ((param_1 & 0xff) < local_14) {
      local_14 = (uint)(byte)((char)local_14 - local_2c);
    }
    if (local_10 < (param_2 & 0xff)) {
      local_10 = (uint)(byte)((char)local_10 + local_30);
    }
    if ((param_2 & 0xff) < local_10) {
      local_10 = (uint)(byte)((char)local_10 - local_30);
    }
    FUN_00454b7e(this,local_14,local_10,'\0');
  }
  return;
}

