/* Ghidra pseudocode, not original source. Address: 0045218f */

void __thiscall FUN_0045218f(void *this,byte param_1,byte param_2,uint param_3,uint param_4)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  undefined4 uVar6;
  uint local_38;
  byte *local_34;
  byte *local_30;
  char *local_24;
  char *local_20;
  char *local_1c;
  uint local_8;
  
  bVar1 = (char)(*(int *)((int)this + 4) / 0x30) + param_1;
  bVar2 = (char)(*(int *)((int)this + 8) / 0x30) + param_2;
  iVar3 = FUN_0047fa40(&DAT_004ae4a8,0,0,4);
  local_34 = (byte *)(iVar3 + ((uint)bVar1 + (uint)bVar2 * (uint)DAT_004b422c) * 0x900);
  iVar3 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  local_30 = (byte *)(iVar3 + 0xc80 + (uint)bVar1 + (uint)bVar2 * (uint)DAT_004b422c);
  iVar3 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  local_20 = (char *)(iVar3 + 0x12c0 + (uint)bVar1 + (uint)bVar2 * (uint)DAT_004b422c);
  iVar3 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  local_1c = (char *)(iVar3 + 8000 + (uint)bVar1 + (uint)bVar2 * (uint)DAT_004b422c);
  iVar3 = FUN_0047fa40(&DAT_004af4a8,0,0,4);
  local_24 = (char *)(iVar3 + (uint)bVar1 + (uint)bVar2 * (uint)DAT_004b422c);
  local_8 = (uint)param_2 * 0x30;
  iVar3 = local_8 + (param_4 & 0xff) * 0x30;
  FUN_0041e5db();
  for (; (int)local_8 < iVar3; local_8 = local_8 + 0x30) {
    FUN_0047eac4();
    for (local_38 = (uint)param_1 * 0x30;
        (int)local_38 < (int)((uint)param_1 * 0x30 + (param_3 & 0xff) * 0x30);
        local_38 = local_38 + 0x30) {
      FUN_0047eac4();
      iVar4 = FUN_00453b6d(this,local_38,local_8);
      if (iVar4 == 0) {
        if ((*(int *)((int)this + 100) == 0) && (*(int *)((int)this + 0x68) == 0)) {
          FUN_00451913((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                       (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),0x30,0x30,local_34,0);
          if ((*(char *)((int)this + 0x1b85) != -1) && (*local_24 != '\0')) {
            FUN_00451dbd(this,(byte *)(local_38 + *(int *)((int)this + 0x3c)),
                         (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),'(');
          }
        }
        else {
          FUN_00451913((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                       (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),0x30,0x30,local_34,0);
          if (*local_20 != -1) {
            FUN_00451dbd(this,(byte *)(local_38 + *(int *)((int)this + 0x3c)),
                         (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),
                         (-(*(int *)((int)this + 100) != 0) & 0xe2U) + 0x5a);
          }
          if ((*(char *)((int)this + 0x1b85) != -1) && (*local_24 != '\0')) {
            uVar6 = 4;
            pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0xcc0,0,4);
            FUN_00451913((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                         (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),0x30,0x30,pbVar5,uVar6);
          }
        }
        if (*local_1c != -1) {
          FUN_00452744((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                       (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),*local_1c);
        }
        if (*(char *)((int)this + 0x6c) != -1) {
          FUN_00451913((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                       (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),0x30,0x30,
                       (byte *)((int)this + 0x6f),4);
        }
        iVar4 = FUN_00451ecd(this,local_38,local_8);
        if (iVar4 != 0) {
          if (((uint)*(byte *)((int)this + 0x54) == (int)local_38 / 0x30) &&
             ((uint)*(byte *)((int)this + 0x55) == (int)local_8 / 0x30)) {
            uVar6 = 4;
            pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1ec0,0,4);
            FUN_00451913((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                         (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),0x30,0x30,pbVar5,uVar6);
          }
          else {
            uVar6 = 4;
            pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x15c0,0,4);
            FUN_00451913((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                         (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),0x30,0x30,pbVar5,uVar6);
          }
        }
        if (((*local_30 != 0xff) && (*local_30 < 0x73)) && (*(char *)((int)this + 0x6d) != '\0')) {
          FUN_0043eb1f((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                       (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),(uint)*local_30);
        }
        if (*(char *)((int)this + 0x6d) != -1) {
          FUN_00451913((byte *)(local_38 + *(int *)((int)this + 0x3c)),
                       (HGLOBAL)(local_8 + *(int *)((int)this + 0x40)),0x30,0x30,
                       (byte *)((int)this + 0x96f),4);
        }
      }
      local_34 = local_34 + 0x900;
      local_30 = local_30 + 1;
      local_20 = local_20 + 1;
      local_24 = local_24 + 1;
      local_1c = local_1c + 1;
    }
    local_34 = local_34 + ((uint)DAT_004b422c - (param_3 & 0xff)) * 0x900;
    local_30 = local_30 + ((uint)DAT_004b422c - (param_3 & 0xff));
    local_20 = local_20 + ((uint)DAT_004b422c - (param_3 & 0xff));
    local_24 = local_24 + ((uint)DAT_004b422c - (param_3 & 0xff));
    local_1c = local_1c + ((uint)DAT_004b422c - (param_3 & 0xff));
  }
  FUN_0041e5f6();
  return;
}

