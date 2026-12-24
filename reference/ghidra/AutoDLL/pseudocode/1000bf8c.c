/* Ghidra pseudocode, not original source. Address: 1000bf8c */


undefined4 FUN_1000bf8c(void)

{
  undefined4 in_EAX;
  undefined4 extraout_EAX;
  int iVar1;
  LPCRITICAL_SECTION lpCriticalSection;
  
  if (DAT_1001f7d0 != 0) {
    lpCriticalSection = (LPCRITICAL_SECTION)(&DAT_1001f650 + DAT_1001f7d0 * 0x18);
    iVar1 = DAT_1001f7d0;
    do {
      DeleteCriticalSection(lpCriticalSection);
      DAT_1001f7d0 = DAT_1001f7d0 + -1;
      lpCriticalSection = lpCriticalSection + -1;
      iVar1 = iVar1 + -1;
      in_EAX = extraout_EAX;
    } while (iVar1 != 0);
  }
  return CONCAT31((int3)((uint)in_EAX >> 8),1);
}

