/* Ghidra pseudocode, not original source. Address: 0040b940 */

void __cdecl FUN_0040b940(byte param_1,char *param_2)

{
  int iVar1;
  undefined *local_28 [4];
  undefined *local_18;
  tagRECT local_14;
  
  local_28[0] = &DAT_0048b204;
  local_28[1] = &DAT_0048b20c;
  local_28[2] = &DAT_0048b214;
  local_28[3] = &DAT_0048b21c;
  local_18 = &DAT_0048b224;
  if (param_1 < 5) {
    iVar1 = FUN_0040be40(0x4b6a98);
    if (iVar1 != 0) {
      FUN_00476870();
      FUN_00476882();
    }
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ed0a(&DAT_00492f38,0);
    FUN_0040ecbc(&DAT_00492f38,0);
    GetClientRect(DAT_004b6a68,&local_14);
    local_14.top = local_14.top + 0x28;
    FUN_0047d340();
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,0x40,2,0x18,
                 local_28[param_1],1);
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,0x40,1,0x15,
                 local_28[param_1],1);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0041e9b4(&local_14.left,0x20,0x40,local_28[param_1],1,0,0);
    FUN_0041e405();
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c646(0x14);
    FUN_0041e5c2();
    FUN_0047d340();
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,0x40,2,0x18,param_2,1);
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,0x40,1,0x15,param_2,1);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0041e9b4(&local_14.left,0x20,0x40,param_2,1,0,0);
    FUN_0041e405();
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c646(0x28);
    FUN_0041e5c2();
  }
  return;
}

