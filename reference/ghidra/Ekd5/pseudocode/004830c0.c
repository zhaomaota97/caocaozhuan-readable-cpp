/* Ghidra pseudocode, not original source. Address: 004830c0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004830c0(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int local_8;
  int local_4;
  
  GetModuleFileNameA((HMODULE)0x0,&DAT_004bccd8,0x104);
  _DAT_004bcc84 = &DAT_004bccd8;
  pbVar2 = DAT_004bd888;
  if (*DAT_004bd888 == 0) {
    pbVar2 = &DAT_004bccd8;
  }
  FUN_00483160(pbVar2,(undefined4 *)0x0,(byte *)0x0,&local_8,&local_4);
  puVar1 = (undefined4 *)FUN_00482890(local_4 + local_8 * 4);
  if (puVar1 == (undefined4 *)0x0) {
    __amsg_exit(8);
  }
  FUN_00483160(pbVar2,puVar1,(byte *)(puVar1 + local_8),&local_8,&local_4);
  _DAT_004bcc6c = puVar1;
  _DAT_004bcc68 = local_8 + -1;
  return;
}

