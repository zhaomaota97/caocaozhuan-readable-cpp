/* Ghidra pseudocode, not original source. Address: 0043a4bf */

int __thiscall FUN_0043a4bf(void *this,byte *param_1)

{
  byte bVar1;
  uint uVar2;
  int local_8;
  
  bVar1 = FUN_00435991(param_1);
  local_8 = 0;
  if ((bVar1 < 0x12) || (0x16 < bVar1)) {
    uVar2 = FUN_0043f84d(this);
    if (10 < (uVar2 & 0xff)) {
      uVar2 = FUN_0043f84d(this);
      local_8 = (uVar2 & 0xff) - 10;
    }
  }
  else {
    local_8 = 8;
  }
  return local_8;
}

