/* Ghidra pseudocode, not original source. Address: 00453840 */

void __cdecl FUN_00453840(byte param_1,byte param_2)

{
  undefined1 *puVar1;
  
  if ((param_1 < DAT_004b422c) && (param_2 < DAT_004b422d)) {
    puVar1 = (undefined1 *)
             FUN_0047fa40(&DAT_004af4a8,(uint)param_2 * (uint)DAT_004b422c + (uint)param_1,0,4);
    *puVar1 = 1;
  }
  return;
}

