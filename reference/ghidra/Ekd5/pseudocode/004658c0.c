/* Ghidra pseudocode, not original source. Address: 004658c0 */

void __fastcall FUN_004658c0(int *param_1)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  int local_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  if ((char)param_1[5] == '\0') {
    local_10 = 0;
    local_c = 2;
    local_8 = 2;
    FUN_00463cfb(param_1,2,(int)&local_10);
    FUN_004654e1(param_1);
  }
  else {
    SendMessageA((HWND)param_1[4],0x1009,0,0);
  }
  if (DAT_004b7504 != 0xffff) {
    bVar1 = FUN_00406610((int)(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48));
    for (local_1c = 0; local_1c < 0x44; local_1c = local_1c + 1) {
      uVar3 = FUN_00409580(&DAT_004af4c0 + local_1c * 0x46,(uint)bVar1);
      if ((uVar3 & 0xff) != 0) {
        uVar3 = FUN_00409580(&DAT_004af4c0 + local_1c * 0x46,(uint)bVar1);
        bVar2 = FUN_004065d0((int)(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48
                                  ));
        if ((uVar3 & 0xff) <= (uint)bVar2) {
          FUN_00463d83(param_1,0,local_1c);
        }
      }
    }
    FUN_004640cd(param_1);
    FUN_00464d2b(param_1,0,0);
  }
  return;
}

