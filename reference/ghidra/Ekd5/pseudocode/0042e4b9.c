/* Ghidra pseudocode, not original source. Address: 0042e4b9 */

char __cdecl
FUN_0042e4b9(byte *param_1,HGLOBAL param_2,int param_3,byte param_4,uint param_5,int param_6,
            byte param_7,byte *param_8)

{
  bool bVar1;
  bool bVar2;
  byte bVar3;
  int iVar4;
  byte *pbVar5;
  uint uVar6;
  char *pcVar7;
  byte bVar8;
  byte bVar9;
  int iVar10;
  char local_1c9;
  uint local_1a0;
  uint local_17c;
  byte local_178 [308];
  int local_44 [6];
  uint local_2c;
  uint local_28;
  int local_24;
  byte *local_20;
  uint local_1c;
  int local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  bVar3 = param_4;
  _param_4 = (uint)param_4;
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485375;
  local_10 = ExceptionList;
  local_28 = local_28 & 0xffffff00;
  local_14 = CONCAT31(local_14._1_3_,0x14);
  local_1c = 0;
  local_18 = 0;
  ExceptionList = &local_10;
  FUN_0042c557();
  if ((param_8 != (byte *)0x0) && ((param_5 & 0x20) != 0)) {
    local_1c = (uint)*param_8;
  }
  bVar8 = 0;
  while (*(int *)(param_3 + (uint)bVar8 * 4) != 0) {
    for (bVar9 = 0; *(char *)(*(int *)(param_3 + (uint)bVar8 * 4) + (uint)bVar9) != '\0';
        bVar9 = bVar9 + 1) {
    }
    if (bVar9 < param_7) {
      bVar9 = param_7;
    }
    bVar8 = bVar8 + 1;
    param_7 = bVar9;
  }
  if (param_7 < 9) {
    param_7 = 8;
  }
  bVar9 = param_7 + (-((param_5 & 0x80) != 0) & 2U);
  if ((param_5 & 0x80) == 0) {
    if (bVar8 <= bVar3) {
      _param_4 = (uint)bVar8;
    }
  }
  else if (bVar3 < bVar8) {
    local_28 = CONCAT31(local_28._1_3_,1);
  }
  else {
    _param_4 = (uint)bVar8;
  }
  FUN_0042f890(local_178,param_3,param_6,(uint)bVar9,_param_4);
  local_8 = 0;
  iVar10 = ((_param_4 * (local_14 & 0xff) + 0x1f & 0xfffffff0) / 0x30 + 1) * 0x30;
  if (param_1 < (byte *)0x10) {
    param_1 = (byte *)0x10;
  }
  if ((byte *)0x277 < param_1 + (uint)bVar9 * 8 + 0x30) {
    param_1 = (byte *)(0x278 - ((uint)bVar9 * 8 + 0x30));
  }
  if (param_2 < (HGLOBAL)0x30) {
    param_2 = (HGLOBAL)0x30;
  }
  FUN_0040b922();
  FUN_0042b81b(0);
  local_24 = ((uint)bVar9 * 8 + 0x10) / 0x30 + 1;
  if ((param_5 & 0x40) == 0) {
    FUN_004735bb(&DAT_004b6930,param_1,param_2,local_24 * 0x30,iVar10,0);
    pcVar7 = (char *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0047e251((int)(param_1 + 8),(int)param_2 + 8,(uint)bVar9 << 3,_param_4 * (local_14 & 0xff),
                 pcVar7);
  }
  else {
    FUN_00473202(param_1,param_2,local_24 * 0x30,iVar10,0,0);
  }
  iVar10 = ((iVar10 + -0x10) - (local_14 & 0xff) * _param_4 >> 1) + 8;
  local_20 = param_1 + (uint)bVar9 * 8 + 0x10;
  FUN_0042f810(local_44,(uint)local_20 >> 3,(int)param_2 + iVar10,_param_4 * (local_14 & 0xff),
               _param_4,(uint)bVar8);
  local_8 = CONCAT31(local_8._1_3_,1);
  if ((local_28 & 0xff) == 1) {
    if ((param_8 != (byte *)0x0) && ((param_5 & 0x20) != 0)) {
      FUN_00473a5b(local_44,local_1c);
    }
    FUN_004736ec(local_44);
  }
  if ((param_5 & 0x80) == 0) {
    FUN_004740e5(local_178,((uint)param_1 >> 3) + 1,(int)param_2 + iVar10,0x14,'\0');
  }
  else {
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ec84(&DAT_00492f38,0xac);
    FUN_0040ecbc(&DAT_00492f38,0);
    local_17c = 0;
    while (local_17c < _param_4) {
      iVar4 = FUN_0047fc5a(*(char **)(param_3 + (local_17c + local_1c) * 4));
      MoveToXY(&DAT_00492f38,((uint)param_1 >> 3) + 1 + ((uint)bVar9 - iVar4 >> 1),
               (int)param_2 +
               local_17c * (local_14 & 0xff) + (int)((local_14 & 0xff) - 0x10) / 2 + iVar10);
      FUN_0040faa0();
      local_17c = (uint)(byte)((char)local_17c + 1);
    }
  }
  FUN_00426066(0x497fb0);
  FUN_0042c600();
  local_2c = 0xfffe;
  bVar1 = false;
  do {
    FUN_0047eac4();
    if ((param_5 & 0x80) == 0) {
      FUN_0042b81b(0);
      iVar4 = FUN_00425c0d(&DAT_00497fb0);
      if (iVar4 == 1) {
        bVar3 = FUN_004741df(local_178);
        local_1a0 = (uint)bVar3;
        if (local_1a0 != 0xff) goto LAB_0042efef;
        iVar4 = FUN_00474237(local_178);
        if ((iVar4 == 0) && ((param_5 & 1) == 0)) {
          local_1a0 = 0xfffe;
          goto LAB_0042efef;
        }
      }
    }
    else {
      FUN_00425bc2(&DAT_00497fb0);
      pbVar5 = (byte *)FUN_00425c26(0x497fb0);
      uVar6 = FUN_00425c37(0x497fb0);
      bVar2 = false;
      if ((((pbVar5 < param_1) || (local_20 <= pbVar5)) || (uVar6 < (uint)((int)param_2 + iVar10)))
         || ((int)param_2 + iVar10 + _param_4 * (local_14 & 0xff) <= uVar6)) {
        local_1a0 = 0xfffe;
        if (((local_20 <= pbVar5) && (pbVar5 < local_20 + 0x10)) &&
           (((uint)((int)param_2 + iVar10) <= uVar6 &&
            (uVar6 < (int)param_2 + iVar10 + _param_4 * (local_14 & 0xff))))) {
          bVar2 = true;
        }
      }
      else {
        local_1a0 = ((uVar6 - (int)param_2) - iVar10) / (local_14 & 0xff);
      }
      if (local_2c != local_1a0) {
        if (local_2c != 0xfffe) {
          if (bVar1) {
            bVar1 = false;
          }
          else {
            FUN_0047cae3(0);
            pbVar5 = (byte *)FUN_0040e090(&DAT_004af490);
            FUN_0047e09b(param_1 + 8,(HGLOBAL)((int)param_2 + local_2c * (local_14 & 0xff) + iVar10)
                         ,(uint)bVar9 << 3,0x14,pbVar5);
          }
        }
        if (local_1a0 != 0xfffe) {
          pcVar7 = (char *)FUN_0040e090(&DAT_004af490);
          FUN_0047e251((int)(param_1 + 8),(int)param_2 + local_1a0 * (local_14 & 0xff) + iVar10,
                       (uint)bVar9 << 3,0x14,pcVar7);
          FUN_0041e6a3((int)(param_1 + 0xc),(int)param_2 + local_1a0 * (local_14 & 0xff) + iVar10,
                       (uint)bVar9 * 8 + -8,0x14,1,0x3a);
        }
        FUN_00426066(0x497fb0);
        local_2c = local_1a0;
      }
      iVar4 = FUN_00425c0d(&DAT_00497fb0);
      if (iVar4 == 1) {
        bVar1 = false;
        if (((local_28 & 0xff) == 1) && (uVar6 = FUN_0047371d(local_44), uVar6 != local_1c)) {
          local_18 = 1;
          local_1c = uVar6;
        }
        FUN_00425bc2(&DAT_00497fb0);
        pbVar5 = (byte *)FUN_00425c26(0x497fb0);
        uVar6 = FUN_00425c37(0x497fb0);
        if ((((pbVar5 < param_1) || (local_20 <= pbVar5)) || (uVar6 < (uint)((int)param_2 + iVar10))
            ) || ((int)param_2 + iVar10 + _param_4 * (local_14 & 0xff) <= uVar6)) {
          local_1a0 = 0xff;
        }
        if (local_18 != 0) {
          bVar1 = true;
          local_2c = 0xff;
          local_1a0 = 0xff;
          FUN_0041e5db();
          pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
          FUN_0047e09b(param_1 + 8,(HGLOBAL)((int)param_2 + iVar10),(uint)bVar9 << 3,
                       _param_4 * (local_14 & 0xff),pbVar5);
          FUN_0040ec84(&DAT_00492f38,0xac);
          local_17c = 0;
          while (local_17c < _param_4) {
            iVar4 = FUN_0047fc5a(*(char **)(param_3 + (local_17c + local_1c) * 4));
            MoveToXY(&DAT_00492f38,((uint)param_1 >> 3) + 1 + ((uint)bVar9 - iVar4 >> 1),
                     (int)param_2 +
                     (int)((local_14 & 0xff) - 0x10) / 2 + iVar10 + local_17c * (local_14 & 0xff));
            FUN_0040faa0();
            local_17c = (uint)(byte)((char)local_17c + 1);
          }
          FUN_0041e5f6();
          FUN_00426066(0x497fb0);
          local_18 = 0;
          FUN_0042c600();
        }
        if ((((local_1a0 != 0xfffe) && (local_1a0 != 0xff)) && (!bVar1)) || (!bVar2))
        goto LAB_0042efef;
      }
    }
    iVar4 = FUN_00425c0d(&DAT_00497fb0);
    if ((iVar4 == 2) && ((param_5 & 1) == 0)) {
      local_1a0 = 0xfffe;
LAB_0042efef:
      FUN_0042c600();
      if ((param_5 & 0x40) == 0) {
        FUN_00473623(0x4b6930);
      }
      if ((param_8 != (byte *)0x0) && ((param_5 & 0x20) != 0)) {
        *param_8 = (byte)local_1c;
      }
      if (local_1a0 == 0xfffe) {
        local_1c9 = -1;
      }
      else {
        local_1c9 = (byte)local_1c + (char)local_1a0;
      }
      local_8 = local_8 & 0xffffff00;
      FUN_0042b510();
      local_8 = 0xffffffff;
      FUN_0042fa20((int)local_178);
      ExceptionList = local_10;
      return local_1c9;
    }
  } while( true );
}

