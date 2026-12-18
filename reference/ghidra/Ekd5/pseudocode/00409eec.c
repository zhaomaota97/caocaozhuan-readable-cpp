/* Ghidra pseudocode, not original source. Address: 00409eec */

uint __fastcall FUN_00409eec(int *param_1)

{
  uint uVar1;
  
  if ((*param_1 == 0) || (param_1[1] == 0)) {
    uVar1 = (uint)param_1 & 0xffff0000;
  }
  else {
    if (*(int *)(*param_1 + 0x20) == 0) {
      switch(*(undefined2 *)(*param_1 + 0xe)) {
      case 1:
      case 2:
      case 4:
      case 8:
        return 1 << ((byte)*(undefined2 *)(*param_1 + 0xe) & 0x1f);
      }
    }
    uVar1 = CONCAT22((short)((uint)param_1 >> 0x10),*(undefined2 *)(*param_1 + 0x20));
  }
  return uVar1;
}

