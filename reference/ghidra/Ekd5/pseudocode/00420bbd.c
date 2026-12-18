/* Ghidra pseudocode, not original source. Address: 00420bbd */

undefined4 __cdecl FUN_00420bbd(undefined1 param_1,uint param_2)

{
  undefined3 uVar1;
  int *piVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar3;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined1 local_8;
  
  piVar2 = (int *)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24);
  switch(param_1) {
  case 0x17:
  case 0x18:
  case 0x31:
  case 0x32:
    local_8 = FUN_0041dff0((int)piVar2);
    uVar1 = extraout_var;
    break;
  case 0x19:
  case 0x1a:
  case 0x33:
  case 0x34:
    local_8 = FUN_0041e010((int)piVar2);
    uVar1 = extraout_var_00;
    break;
  case 0x1b:
  case 0x1c:
  case 0x35:
  case 0x36:
    iVar3 = FUN_0043ffed(piVar2);
    if (iVar3 == 0) {
      local_8 = FUN_0041df90((int)piVar2);
      uVar1 = extraout_var_02;
    }
    else {
      local_8 = FUN_0041dfd0((int)piVar2);
      uVar1 = extraout_var_01;
    }
    break;
  case 0x1d:
  case 0x1e:
  case 0x37:
  case 0x38:
    local_8 = FUN_0041dfb0((int)piVar2);
    uVar1 = extraout_var_03;
    break;
  default:
    uVar1 = 0;
    local_8 = 3;
    break;
  case 0x30:
    local_8 = FUN_00425b30((int)piVar2);
    uVar1 = extraout_var_04;
  }
  return CONCAT31(uVar1,local_8);
}

