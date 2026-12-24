/* Ghidra pseudocode, not original source. Address: 1000a2a2 */


/* WARNING: Function: __EH_prolog3 replaced with injection: EH_prolog3 */
/* WARNING: Function: __EH_epilog3 replaced with injection: EH_epilog3 */
/* WARNING: Unable to track spacebase fully for stack */

void FUN_1000a2a2(void)

{
  void *pvVar1;
  DWORD *pDVar2;
  DWORD DStack_28;
  undefined1 auStack_20 [24];
  undefined4 local_8;
  undefined4 uStack_4;
  
  uStack_4 = 0;
  pDVar2 = (DWORD *)auStack_20;
  local_8 = 0;
  if (DAT_1001e0d0 != 0xffffffff) {
    DStack_28 = 0x1000a2c2;
    pvVar1 = (void *)FUN_1000d89e(DAT_1001e0d0);
    pDVar2 = (DWORD *)auStack_20;
    if (pvVar1 != (void *)0x0) {
      pDVar2 = &DStack_28;
      DStack_28 = DAT_1001e0d0;
      FUN_1000d8aa();
      destroy_fls(pvVar1);
    }
  }
  pDVar2[-1] = 0x1000a2e0;
  return;
}

