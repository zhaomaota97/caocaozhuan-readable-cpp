/* Ghidra pseudocode, not original source. Address: 0040f941 */

void __cdecl FUN_0040f941(byte *param_1,int param_2)

{
  uint uVar1;
  uint local_c;
  byte *local_8;
  
  if (param_2 != 1) {
    local_8 = param_1;
    for (local_c = 0; (int)local_c < param_2 * 0x10; local_c = local_c + 1) {
      *local_8 = *local_8 | *local_8 << 1;
      if ((param_2 != 1) &&
         (uVar1 = (int)local_c >> 0x1f, ((local_c ^ uVar1) - uVar1 & 1 ^ uVar1) == uVar1)) {
        *local_8 = *local_8 | (local_8[1] & 0x80) != 0;
      }
      local_8 = local_8 + 1;
    }
  }
  return;
}

