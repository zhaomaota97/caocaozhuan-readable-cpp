/* Ghidra pseudocode, not original source. Address: 0045de9c */

void __thiscall FUN_0045de9c(void *this,undefined4 param_1)

{
  code *local_8;
  
  local_8 = (code *)0x0;
  switch(param_1) {
  case 0:
    local_8 = FUN_0045dcee;
    break;
  case 1:
    local_8 = FUN_0045dd32;
    break;
  case 2:
    local_8 = FUN_0045dd81;
    break;
  case 3:
    local_8 = FUN_0045ddd0;
    break;
  case 4:
    local_8 = FUN_0045de14;
    break;
  case 5:
    local_8 = FUN_0045de58;
  }
  if (local_8 != (code *)0x0) {
    FUN_0045bdc3((int)this + 10,*(int *)((int)this + 4),local_8,0,*(undefined4 *)this);
  }
  return;
}

