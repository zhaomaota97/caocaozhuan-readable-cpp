/* Ghidra pseudocode, not original source. Address: 10001840 */


int FUN_10001840(int param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  LOCK();
  if (DAT_1001e000 == 0) {
    DAT_1001e000 = 0;
  }
  UNLOCK();
  uVar1 = param_3;
  if ((1 < (int)DAT_1001e000) && (uVar1 = param_3 / DAT_1001e000, uVar1 == 0)) {
    uVar1 = 1;
  }
  iVar2 = (*DAT_1001e9ac)(param_1,param_2,uVar1,param_4);
  if (iVar2 == 0) {
    return 0;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9cc);
  uVar1 = 0;
  uVar5 = DAT_1001eef0;
  if (DAT_1001eef0 != 0) {
    piVar3 = &DAT_1001e9f4;
    do {
      if ((piVar3[-1] == param_1) && (*piVar3 == iVar2)) {
        uVar5 = uVar1;
        if (uVar1 != DAT_1001eef0) goto LAB_1000190d;
        break;
      }
      uVar1 = uVar1 + 1;
      piVar3 = piVar3 + 5;
    } while (uVar1 < DAT_1001eef0);
  }
  uVar1 = uVar5;
  if (DAT_1001eef0 < 0x40) {
    DAT_1001eef0 = DAT_1001eef0 + 1;
  }
  else {
    uVar1 = 0;
    uVar5 = 1;
    if (1 < DAT_1001eef0) {
      iVar6 = 0;
      iVar4 = 0x14;
      do {
        if (*(uint *)((int)&DAT_1001ea00 + iVar4) < *(uint *)((int)&DAT_1001ea00 + iVar6)) {
          uVar1 = uVar5;
          iVar6 = iVar4;
        }
        uVar5 = uVar5 + 1;
        iVar4 = iVar4 + 0x14;
      } while (uVar5 < DAT_1001eef0);
    }
  }
LAB_1000190d:
  (&DAT_1001e9f0)[uVar1 * 5] = param_1;
  DAT_1001eef4 = DAT_1001eef4 + 1;
  (&DAT_1001e9f4)[uVar1 * 5] = iVar2;
  (&DAT_1001e9f8)[uVar1 * 5] = param_3;
  (&DAT_1001e9fc)[uVar1 * 5] = param_4;
  (&DAT_1001ea00)[uVar1 * 5] = DAT_1001eef4;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9cc);
  return iVar2;
}

