/* Ghidra pseudocode, not original source. Address: 00401c88 */

void __thiscall FUN_00401c88(void *this,byte param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  undefined2 *puVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  int local_3b4;
  int local_3b0;
  int local_3a8 [232];
  uint local_8;
  
  local_8 = local_8 & 0xffffff00;
  for (bVar1 = 0; (bVar1 < param_1 && (*(char *)(param_2 + (uint)bVar1) != -1)); bVar1 = bVar1 + 1)
  {
    puVar3 = (undefined2 *)
             FUN_00403360((int)(&DAT_004b2c50 + (uint)*(byte *)(param_2 + (uint)bVar1) * 0x24));
    uVar6 = FUN_0044fa7e(CONCAT22((short)((uint)puVar3 >> 0x10),*puVar3));
    uVar5 = local_8 & 0xff;
    local_3b4 = (int)uVar6;
    local_3a8[uVar5 * 2] = local_3b4;
    local_3b0 = (int)((ulonglong)uVar6 >> 0x20);
    local_3a8[uVar5 * 2 + 1] = local_3b0;
    local_3a8[(local_8 & 0xff) * 2] = local_3a8[(local_8 & 0xff) * 2] + 0x18;
    local_3a8[(local_8 & 0xff) * 2 + 1] = local_3a8[(local_8 & 0xff) * 2 + 1] + 0x18;
    if ((-1 < local_3a8[(local_8 & 0xff) * 2]) &&
       (((uVar5 = local_8 & 0xff, iVar4 = FUN_00455e44(0x4b4250), local_3a8[uVar5 * 2] < iVar4 &&
         (0x37 < local_3a8[(local_8 & 0xff) * 2 + 1])) &&
        (uVar5 = local_8 & 0xff, iVar4 = FUN_00455e6b(0x4b4250),
        local_3a8[uVar5 * 2 + 1] < iVar4 + 0x38)))) {
      bVar2 = (byte)local_8 + 1;
      local_8 = CONCAT31(local_8._1_3_,bVar2);
      if ((uint)bVar2 + (uint)*(byte *)((int)this + 0x2a4) == 0x74) break;
    }
  }
  FUN_004019a4(this,(byte)local_8,(int)local_3a8);
  return;
}

