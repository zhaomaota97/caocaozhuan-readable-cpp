/* Ghidra pseudocode, not original source. Address: 004270d3 */

undefined2 __cdecl FUN_004270d3(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 *puVar4;
  
  uVar1 = FUN_00426bb6(6);
  if (((param_3 < uVar1) && (uVar1 = FUN_00426bb6(4), param_2 < uVar1)) &&
     (uVar1 = FUN_00426bb6(2), param_1 < uVar1)) {
    uVar1 = FUN_00426bb6(2);
    uVar2 = FUN_00426bb6(4);
    uVar3 = FUN_00426bb6(2);
    puVar4 = (undefined2 *)
             FUN_0047fa40(&DAT_004aeb38,
                          ((uint)param_3 * (uint)uVar1 * (uint)uVar2 + (uint)param_2 * (uint)uVar3 +
                          (uint)param_1) * 2 + 0x10,0,4);
    return *puVar4;
  }
  return 0xf000;
}

