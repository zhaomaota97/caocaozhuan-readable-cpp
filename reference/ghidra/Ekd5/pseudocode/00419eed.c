/* Ghidra pseudocode, not original source. Address: 00419eed */

void __cdecl FUN_00419eed(UINT param_1,UINT param_2)

{
  BOOL BVar1;
  tagMSG local_20;
  
  do {
    BVar1 = PeekMessageA(&local_20,DAT_004b6a68,param_1,param_2,1);
  } while (BVar1 != 0);
  return;
}

