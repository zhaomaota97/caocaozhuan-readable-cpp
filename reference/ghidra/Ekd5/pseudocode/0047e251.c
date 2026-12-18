/* Ghidra pseudocode, not original source. Address: 0047e251 */

void __cdecl FUN_0047e251(int param_1,int param_2,uint param_3,int param_4,char *param_5)

{
  int iVar1;
  undefined4 *puVar2;
  HGLOBAL hMem;
  char *pcVar3;
  uint uVar4;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_24 = param_1 + (&DAT_004b8598)[DAT_004bd044 * 2];
  local_20 = param_2 + (&DAT_004b859c)[DAT_004bd044 * 2];
  local_1c = param_1 + param_3 + -1 + (&DAT_004b8598)[DAT_004bd044 * 2];
  local_18 = param_4 + param_2 + -1 + (&DAT_004b859c)[DAT_004bd044 * 2];
  iVar1 = FUN_0047d689(&local_14,&local_24,(int *)(&DAT_004b8be0 + DAT_004bd044 * 0x10));
  if (iVar1 != 0) {
    puVar2 = (undefined4 *)FUN_0047d308(local_14,local_10);
    uVar4 = (local_c - local_14) + 1;
    iVar1 = (local_8 - local_10) + 1;
    if ((int)(&DAT_004b88b8)[DAT_004bd044] < 4) {
      hMem = GlobalAlloc(0,param_4 * param_3 + 1);
      pcVar3 = GlobalLock(hMem);
      FUN_0047f794(uVar4,iVar1,*(int *)(&DAT_004ba570 + DAT_004bd044 * 4),param_3,puVar2,
                   (undefined4 *)
                   (pcVar3 + ((local_14 + (local_10 - local_20) * param_3) - local_24)));
      FUN_0047f8ac(param_3,param_4,pcVar3,param_5);
      GlobalUnlock(hMem);
      GlobalFree(hMem);
    }
    else {
      FUN_0047f794(uVar4,iVar1,*(int *)(&DAT_004ba570 + DAT_004bd044 * 4),param_3,puVar2,
                   (undefined4 *)
                   (param_5 + (((local_10 - local_20) * param_3 + local_14) - local_24)));
    }
  }
  return;
}

