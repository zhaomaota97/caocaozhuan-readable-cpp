/* Ghidra pseudocode, not original source. Address: 00453e32 */

void __fastcall FUN_00453e32(void *param_1)

{
  int iVar1;
  
  iVar1 = FUN_00453e97((int)param_1);
  if (iVar1 != 0) {
    FUN_0041e5db();
    FUN_00453e81(param_1,0);
    FUN_00453b48(param_1,*(byte *)((int)param_1 + 0x44),*(byte *)((int)param_1 + 0x45),
                 *(undefined1 *)((int)param_1 + 0x46),*(undefined1 *)((int)param_1 + 0x47));
    FUN_0041e5f6();
  }
  return;
}

