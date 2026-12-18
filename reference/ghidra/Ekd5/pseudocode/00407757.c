/* Ghidra pseudocode, not original source. Address: 00407757 */

int __fastcall FUN_00407757(int param_1)

{
  char *local_c;
  int local_8;
  
  local_8 = 0;
  for (local_c = (char *)(param_1 + 8); *local_c != '\0'; local_c = local_c + 1) {
    if ((*local_c < '0') || ('9' < *local_c)) {
      *(char *)(param_1 + local_8 + 0x37) = *local_c;
      local_8 = local_8 + 1;
    }
    if (0xe < local_8) break;
  }
  *(undefined1 *)(param_1 + local_8 + 0x37) = 0;
  return param_1 + 0x37;
}

