/* Ghidra pseudocode, not original source. Address: 00426923 */

void __cdecl FUN_00426923(uint param_1)

{
  undefined *puVar1;
  
  if ((param_1 & 0xf000) == 0x1000) {
    puVar1 = FUN_0040be60(param_1 & 0xfff);
    FUN_00407757((int)puVar1);
  }
  else {
    FUN_0042aad0(0x4a1100);
  }
  return;
}

