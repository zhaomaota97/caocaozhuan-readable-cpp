/* Ghidra pseudocode, not original source. Address: 00451ecd */

undefined4 __thiscall FUN_00451ecd(void *this,uint param_1,uint param_2)

{
  char cVar1;
  uint local_14;
  undefined4 local_10;
  uint local_c;
  uint local_8;
  
  FUN_0045f710(&local_14);
  local_10 = 0;
  FUN_004065a0(&local_14,(undefined1 *)((int)this + 0x54));
  local_c = (uint)(byte)((ulonglong)param_1 / 0x30);
  local_8 = (uint)(byte)((ulonglong)param_2 / 0x30);
  cVar1 = *(char *)((int)this + 0x61);
  if (cVar1 == '\x01') {
    if (((local_c == (local_14 & 0xff)) && ((int)((local_14 >> 8 & 0xff) - 1) <= (int)local_8)) &&
       (local_8 <= (local_14 >> 8 & 0xff) + 1)) {
      local_10 = 1;
    }
    else if (((local_8 == (local_14 >> 8 & 0xff)) && ((int)((local_14 & 0xff) - 1) <= (int)local_c))
            && (local_c <= (local_14 & 0xff) + 1)) {
      local_10 = 1;
    }
  }
  else if (cVar1 == '\x02') {
    if ((((int)((local_14 >> 8 & 0xff) - 1) <= (int)local_8) &&
        (local_8 <= (local_14 >> 8 & 0xff) + 1)) &&
       (((int)((local_14 & 0xff) - 1) <= (int)local_c && (local_c <= (local_14 & 0xff) + 1)))) {
      local_10 = 1;
    }
  }
  else if (cVar1 == '\x03') {
    if (((local_c == (local_14 & 0xff)) && ((int)((local_14 >> 8 & 0xff) - 2) <= (int)local_8)) &&
       (local_8 <= (local_14 >> 8 & 0xff) + 2)) {
      local_10 = 1;
    }
    else if (((local_8 == (local_14 >> 8 & 0xff)) && ((int)((local_14 & 0xff) - 2) <= (int)local_c))
            && (local_c <= (local_14 & 0xff) + 2)) {
      local_10 = 1;
    }
    else if ((((int)((local_14 >> 8 & 0xff) - 1) <= (int)local_8) &&
             (local_8 <= (local_14 >> 8 & 0xff) + 1)) &&
            (((int)((local_14 & 0xff) - 1) <= (int)local_c && (local_c <= (local_14 & 0xff) + 1))))
    {
      local_10 = 1;
    }
  }
  else if ((local_c == (local_14 & 0xff)) && (local_8 == (local_14 >> 8 & 0xff))) {
    local_10 = 1;
  }
  return local_10;
}

