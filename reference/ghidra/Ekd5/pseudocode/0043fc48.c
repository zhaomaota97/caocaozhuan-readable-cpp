/* Ghidra pseudocode, not original source. Address: 0043fc48 */

undefined4 __fastcall FUN_0043fc48(int *param_1)

{
  uint uVar1;
  undefined3 uVar2;
  char cVar3;
  uint local_8;
  
  uVar1 = FUN_00406947((ushort *)(&DAT_004a1b68 + *param_1 * 0x48));
  local_8 = uVar1 & 0xff;
  if (local_8 < 0x22) {
    uVar2 = 0;
    if (*(byte *)((int)param_1 + 5) < 3) {
      cVar3 = *(char *)((int)param_1 + 5);
    }
    else {
      cVar3 = '\x02';
    }
    cVar3 = (char)uVar1 * '\x03' + cVar3;
  }
  else {
    uVar2 = (undefined3)(uVar1 >> 8);
    cVar3 = (char)uVar1 + 'D';
  }
  return CONCAT31(uVar2,cVar3);
}

