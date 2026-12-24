/* Ghidra pseudocode, not original source. Address: 100014d0 */


int FUN_100014d0(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  
  iVar1 = (*DAT_1001e9b0)(param_1,param_2);
  if (iVar1 == 0) {
    return 0;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9cc);
  if (DAT_1001eef0 != 0) {
    piVar2 = &DAT_1001e9f4;
    uVar3 = 0;
    do {
      if ((piVar2[-1] == param_1) && (*piVar2 == param_2)) {
        (&DAT_1001e9f0)[uVar3 * 5] = *(undefined4 *)(&DAT_1001e9dc + DAT_1001eef0 * 0x14);
        (&DAT_1001e9f4)[uVar3 * 5] = *(undefined4 *)(&DAT_1001e9e0 + DAT_1001eef0 * 0x14);
        (&DAT_1001e9f8)[uVar3 * 5] = *(undefined4 *)(&DAT_1001e9e4 + DAT_1001eef0 * 0x14);
        (&DAT_1001e9fc)[uVar3 * 5] = *(undefined4 *)(&DAT_1001e9e8 + DAT_1001eef0 * 0x14);
        (&DAT_1001ea00)[uVar3 * 5] = *(undefined4 *)(&DAT_1001e9ec + DAT_1001eef0 * 0x14);
        DAT_1001eef0 = DAT_1001eef0 - 1;
        break;
      }
      uVar3 = uVar3 + 1;
      piVar2 = piVar2 + 5;
    } while (uVar3 < DAT_1001eef0);
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9cc);
  return iVar1;
}

