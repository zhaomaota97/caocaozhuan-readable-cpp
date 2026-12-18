/* Ghidra pseudocode, not original source. Address: 004431af */

void __thiscall FUN_004431af(void *this,int param_1,ushort *param_2,int param_3)

{
  HGLOBAL pvVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  byte bVar8;
  byte *local_48;
  byte *local_44;
  int local_20;
  ushort *local_c;
  
  iVar4 = (uint)(param_1 != 0) * 0x2c;
  pvVar1 = *(HGLOBAL *)((int)this + iVar4 + 0x20);
  if (param_1 == 0) {
    local_44 = (byte *)(*(int *)((int)this + 0x1c) + -0x10);
  }
  else {
    local_44 = (byte *)(*(int *)((int)this + iVar4 + 0x1c) + 0x140);
  }
  pbVar6 = *(byte **)((int)this + iVar4 + 0x1c);
  if (param_1 == 0) {
    local_48 = (byte *)(*(int *)((int)this + 0x1c) + 0x130);
  }
  else {
    local_48 = local_44 + -0x10;
  }
  pbVar5 = pbVar6 + 0x10;
  if ((char)*param_2 == '\0') {
    if (param_1 == 0) {
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
      FUN_0047e09b(*(byte **)((int)this + 0x68),*(HGLOBAL *)((int)this + 0x70),0x270,0x80,pbVar6);
    }
    else {
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004aab68,0x27000,0,4);
      FUN_0047e09b(*(byte **)((int)this + 0x68),(HGLOBAL)(*(int *)((int)this + 0x70) + 0x100),0x270,
                   0x80,pbVar6);
    }
  }
  else {
    FUN_0047d1f1(4,0x12,0);
    FUN_0041e5db();
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004aeb50,(-(uint)(param_1 != 0) & 0x100) + 0x198c0,0,4);
    FUN_0047e09b(local_44,(HGLOBAL)((int)pvVar1 + 0x18),0x10,0x10,pbVar7);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ac0,0,4);
    FUN_0047e09b(pbVar6,pvVar1,0x10,0x40,pbVar7);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ec0,0,4);
    FUN_0047e09b(local_48,pvVar1,0x10,0x40,pbVar7);
    FUN_0047dbc3((int)pbVar5,(int)pvVar1,(int)(pbVar6 + 0x130),(int)pvVar1 + 0x3f,0);
    FUN_0041e5f6();
    local_c = param_2;
    if (param_3 == 0) {
      cVar3 = '\x03';
    }
    else {
      cVar3 = FUN_0041c330(0x4b0770);
    }
    bVar2 = true;
    while ((char)*local_c != '\0') {
      local_20 = 5;
      if (!bVar2) {
        FUN_0041e5db();
        FUN_0047d1f1(4,0x12,0);
        FUN_0047dbc3((int)pbVar5,(int)pvVar1,(int)(pbVar6 + 0x130),(int)pvVar1 + 0x3f,0);
        FUN_0041e5f6();
      }
      SendMessageA(DAT_004b6a68,0x202,0,0);
      FUN_0040ed36(&DAT_00492f38,4);
      FUN_0040ec84(&DAT_00492f38,0x1f);
      for (bVar8 = 0; ((char)*local_c != '\0' && (bVar8 < 3)); bVar8 = bVar8 + 1) {
        iVar4 = FUN_0042c8b0((uint)pbVar5 >> 3,(int)pvVar1 + local_20,local_c,1);
        local_c = (ushort *)((int)local_c + iVar4);
        local_20 = local_20 + 0x14;
      }
      FUN_00426066(0x497fb0);
      SendMessageA(DAT_004b6a68,0x202,0,0);
      if (cVar3 == '\0') {
        FUN_0042c646(5);
      }
      else if (cVar3 == '\x01') {
        FUN_0042c646(0xc);
      }
      else if (cVar3 == '\x02') {
        FUN_0042c646(0x14);
      }
      bVar2 = false;
    }
    FUN_00426066(0x497fb0);
  }
  return;
}

