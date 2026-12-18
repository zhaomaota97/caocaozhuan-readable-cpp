/* Ghidra pseudocode, not original source. Address: 004403aa */

void __thiscall FUN_004403aa(void *this,int param_1)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  undefined4 local_c;
  byte local_8;
  
  local_8 = 0x12;
  local_c = 0x1f;
  uVar2 = FUN_0043fc1a((uint)this);
  switch(uVar2 & 0xff) {
  case 0:
    local_c = 0x2a;
    local_8 = 0x12;
    if ((param_1 != 0) && (bVar1 = FUN_00425af0(this,2), CONCAT31(extraout_var,bVar1) != 0)) {
      local_8 = 0x18;
    }
    break;
  case 1:
    local_c = 0xad;
    break;
  case 2:
    local_c = 0xac;
    break;
  case 3:
    local_c = 0xac;
  }
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ed0a(&DAT_00492f38,1);
  FUN_0040ec84(&DAT_00492f38,local_8);
  FUN_0040ecf4(&DAT_00492f38,local_c);
  FUN_004430e0(this);
  FUN_0040faa0();
  FUN_0040ec84(&DAT_00492f38,0x12);
  FUN_0040ecf4(&DAT_00492f38,0);
  FUN_0040ed0a(&DAT_00492f38,0);
  return;
}

