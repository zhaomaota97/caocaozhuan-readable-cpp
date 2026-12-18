/* Ghidra pseudocode, not original source. Address: 004018bd */

void __fastcall FUN_004018bd(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_14;
  undefined4 local_10;
  
  iVar1 = *(int *)(param_1 + 8);
  iVar2 = *(int *)(param_1 + 0xc);
  local_10 = 0;
  do {
    if ((int)(uint)*(byte *)(param_1 + 0x2a4) <= local_10) {
      return;
    }
    *(undefined4 *)(param_1 + 0xa5c + local_10 * 4) = 0;
    for (local_14 = local_10; -1 < local_14; local_14 = local_14 + -1) {
      if (((*(int *)(param_1 + 800 + local_10 * 8) < *(int *)(param_1 + 800 + local_14 * 8) + iVar2)
          && (*(int *)(param_1 + 0x31c + local_10 * 8) <
              *(int *)(param_1 + 0x31c + local_14 * 8) + iVar1)) &&
         (*(int *)(param_1 + 0x31c + local_14 * 8) <
          *(int *)(param_1 + 0x31c + local_10 * 8) + iVar1)) {
        *(undefined4 *)(param_1 + 0xa5c + local_10 * 4) = 1;
        break;
      }
    }
    local_10 = local_10 + 1;
  } while( true );
}

