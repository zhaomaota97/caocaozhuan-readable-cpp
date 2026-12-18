/* Ghidra pseudocode, not original source. Address: 00429017 */

undefined4 __cdecl FUN_00429017(undefined2 *param_1,undefined2 *param_2)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined2 *local_8;
  
  FUN_0041e405();
  FUN_00426abd(extraout_ECX,extraout_EDX);
  local_8 = (undefined2 *)&DAT_0049cf30;
  uVar1 = 4;
  while( true ) {
    if (7 < uVar1) {
      return 0;
    }
    uVar2 = FUN_0042a990(local_8);
    if ((uVar2 & 0x8000) != 0) break;
    uVar1 = uVar1 + 1;
    local_8 = local_8 + 7;
  }
  uVar3 = FUN_0042aa00((int)local_8);
  *param_1 = uVar3;
  uVar3 = FUN_0042aa20((int)local_8);
  *param_2 = uVar3;
  return 1;
}

