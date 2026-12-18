/* Ghidra pseudocode, not original source. Address: 00428a69 */

undefined4 __cdecl FUN_00428a69(undefined2 *param_1)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined *puVar4;
  undefined2 extraout_var;
  undefined4 local_c;
  
  sVar1 = FUN_0042a910(param_1);
  uVar2 = FUN_0042896a(sVar1);
  if (uVar2 == 0xffff) {
    local_c = 0xff;
  }
  else {
    puVar4 = FUN_00426aa8(CONCAT22(extraout_var,uVar2));
    uVar3 = FUN_0042af70((int)puVar4);
    switch(uVar3) {
    case 0:
    case 1:
      local_c = 1;
      break;
    case 2:
    case 3:
      local_c = 3;
      break;
    default:
      local_c = 0xff;
    }
  }
  return local_c;
}

