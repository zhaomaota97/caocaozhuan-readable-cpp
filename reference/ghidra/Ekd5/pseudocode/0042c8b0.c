/* Ghidra pseudocode, not original source. Address: 0042c8b0 */

int __cdecl FUN_0042c8b0(uint param_1,int param_2,ushort *param_3,int param_4)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  ushort *puVar4;
  uint local_18;
  int local_10;
  ushort *local_c;
  
  local_c = param_3;
  local_10 = 0;
  local_18 = param_1;
  while (((byte)*local_c != 10 && ((byte)*local_c != 0))) {
    if ((param_4 != 0) && (iVar3 = FUN_0042c56b(), iVar3 != 0)) {
      param_4 = 0;
    }
    if (param_4 != 0) {
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
    }
    iVar3 = FUN_0047fc3c((uint)(byte)*local_c);
    if (iVar3 == 0) {
      local_c = (ushort *)((int)local_c + 1);
      MoveToXY(&DAT_00492f38,local_18,param_2);
      FUN_0040faa0();
      local_10 = local_10 + 1;
      local_18 = local_18 + 1;
    }
    else {
      bVar1 = *(byte *)((int)local_c + 1);
      uVar2 = *local_c;
      puVar4 = local_c + 1;
      MoveToXY(&DAT_00492f38,local_18,param_2);
      FUN_0040faa0();
      local_10 = local_10 + 2;
      local_18 = local_18 + 2;
      if ((param_4 != 0) && ((uVar2 & 0xff) == 0xa1)) {
        switch(bVar1) {
        case 0x42:
        case 0xa2:
          if ((param_4 != 0) && ((byte)*puVar4 != 0)) {
            FUN_00403340(&DAT_004b1b18,1);
            FUN_0042c4e0();
          }
          break;
        case 0x43:
        case 0x53:
        case 0x54:
          if (((param_4 != 0) && ((byte)*puVar4 != 0)) &&
             (((byte)*puVar4 != 0xa3 || (*(byte *)((int)local_c + 3) != 0xa9)))) {
            FUN_00403340(&DAT_004b1b18,6);
            FUN_0042c4e0();
          }
          break;
        case 0x7e:
          if ((param_4 != 0) && ((byte)*puVar4 != 0)) {
            FUN_00403340(&DAT_004b1b18,6);
            FUN_0042c4e0();
          }
        }
      }
      local_c = puVar4;
    }
  }
  if ((byte)*local_c == 10) {
    local_10 = local_10 + 1;
  }
  if ((byte)*local_c == 0xd) {
    local_10 = local_10 + 2;
  }
  return local_10;
}

