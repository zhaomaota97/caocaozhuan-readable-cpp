/* Ghidra pseudocode, not original source. Address: 004119e7 */

undefined1 __cdecl FUN_004119e7(void *param_1)

{
  ushort uVar1;
  uint uVar2;
  undefined1 uVar3;
  uint local_8;
  
  uVar2 = FUN_004183f7(param_1,2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar1 = FUN_0042a910((undefined2 *)&DAT_004b0770);
    if ((uVar1 & 0x20) == 0) {
      uVar3 = 0;
    }
    else {
      FUN_0041004d(param_1,1,&local_8,4);
      uVar3 = (local_8 & 0xffff) == (uVar2 & 0xffff);
    }
  }
  return uVar3;
}

