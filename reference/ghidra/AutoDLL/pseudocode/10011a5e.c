/* Ghidra pseudocode, not original source. Address: 10011a5e */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

int __cdecl FUN_10011a5e(char *param_1,uint *param_2,uint param_3,int *param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  void *local_14;
  
  if (param_1 == (char *)0xfffffffe) {
    *(undefined1 *)(param_4 + 9) = 1;
    param_4[8] = 0;
    *(undefined1 *)(param_4 + 7) = 1;
    param_4[6] = 9;
  }
  else {
    if (((int)param_1 < 0) || (DAT_1001f660 <= param_1)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      iVar2 = ((uint)param_1 & 0x3f) * 0x38;
      if ((*(byte *)((&DAT_1001f460)[(int)param_1 >> 6] + 0x28 + iVar2) & 1) != 0) {
        FUN_100106a4((uint)param_1);
        iVar3 = -1;
        if ((*(byte *)(iVar2 + 0x28 + (&DAT_1001f460)[(int)param_1 >> 6]) & 1) == 0) {
          *(undefined1 *)(param_4 + 7) = 1;
          param_4[6] = 9;
          *(undefined1 *)(param_4 + 9) = 1;
          param_4[8] = 0;
        }
        else {
          iVar3 = FUN_10011b6f(param_1,param_2,param_3,param_4);
        }
        FUN_10011b67();
        ExceptionList = local_14;
        return iVar3;
      }
    }
    *(undefined1 *)(param_4 + 9) = 1;
    param_4[8] = 0;
    *(undefined1 *)(param_4 + 7) = 1;
    param_4[6] = 9;
    FUN_1000a760((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0,param_4);
  }
  ExceptionList = local_14;
  return -1;
}

