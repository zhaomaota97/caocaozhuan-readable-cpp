/* Ghidra pseudocode, not original source. Address: 00438178 */

void __cdecl FUN_00438178(byte *param_1,int param_2,byte param_3)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  ushort *puVar5;
  uint extraout_EDX;
  uint extraout_EDX_00;
  undefined8 uVar6;
  ushort local_14 [2];
  uint local_10;
  undefined1 local_c;
  char *local_8;
  
  if (param_2 < 9) {
    return;
  }
  local_c = FUN_00435991(param_1);
  iVar2 = FUN_0047fa40(&DAT_004aab68,0x640,0,4);
  local_8 = (char *)(iVar2 + (uint)*param_1 + (uint)param_1[1] * (uint)DAT_004b422c);
  uVar3 = FUN_0043f84d((int *)(&DAT_004b2c50 + (uint)param_3 * 0x24));
  if (((uVar3 & 0xff) != 0xff) && (*local_8 == '\0')) {
    bVar1 = FUN_00435884(param_1);
    if (bVar1 != 0xff) {
      pcVar4 = (char *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_3 * 0x24));
      iVar2 = FUN_0043b420((char *)param_1,pcVar4);
      if (iVar2 == 0) goto LAB_00438246;
    }
    *local_8 = *local_8 + (char)param_2;
  }
LAB_00438246:
  uVar6 = FUN_0041df70((int *)(&DAT_004b2c50 + (uint)param_3 * 0x24));
  uVar3 = (uint)((ulonglong)uVar6 >> 0x20);
  if (0xe < ((uint)uVar6 & 0xff)) {
    uVar6 = FUN_0041df70((int *)(&DAT_004b2c50 + (uint)param_3 * 0x24));
    uVar3 = (uint)((ulonglong)uVar6 >> 0x20);
    if (((uint)uVar6 & 0xff) < 0x11) {
      return;
    }
  }
  local_10 = local_10 & 0xffffff00;
  while ((local_10 & 0xff) < 4) {
    puVar5 = (ushort *)FUN_004359f5(param_1,CONCAT31((int3)(uVar3 >> 8),(char)local_10));
    local_14[0] = *puVar5;
    uVar3 = *puVar5 & 0xff;
    if (uVar3 != 0xff) {
      if (param_2 < 0xb) {
        FUN_00438178((byte *)local_14,param_2 + -1,param_3);
        uVar3 = extraout_EDX_00;
      }
      else {
        FUN_00438178((byte *)local_14,param_2 + -10,param_3);
        uVar3 = extraout_EDX;
      }
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  return;
}

