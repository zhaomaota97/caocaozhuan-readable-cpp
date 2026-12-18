/* Ghidra pseudocode, not original source. Address: 0040c02f */

void __cdecl FUN_0040c02f(int param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  char local_dc [204];
  int local_10;
  uint local_c;
  uint local_8;
  
  local_8 = 0xffff;
  for (local_c = 0; local_c < 0x15; local_c = local_c + 1) {
    if (param_2 == *(int *)(&DAT_0048b230 + local_c * 4)) {
      local_8 = local_c;
    }
  }
  if (local_8 == 0xffff) {
    bVar1 = FUN_0040dfd0((int)(&DAT_004a1b68 + param_2 * 0x48));
    uVar2 = FUN_0047fb13(3);
    local_8 = (uint)bVar1 * 3 + uVar2 + 0x15;
  }
  FUN_0040bf56(local_dc,local_8 + 700);
  local_10 = 0;
  for (local_c = 0; local_dc[local_c] != '\0'; local_c = local_c + 1) {
    if ((local_dc[local_c] == '\\') && (local_dc[local_c + 1] == 'n')) {
      *(undefined1 *)(param_1 + local_10) = 10;
      local_c = local_c + 1;
    }
    else {
      *(char *)(param_1 + local_10) = local_dc[local_c];
    }
    local_10 = local_10 + 1;
  }
  *(undefined1 *)(param_1 + local_10) = 0;
  return;
}

