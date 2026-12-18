/* Ghidra pseudocode, not original source. Address: 00450984 */

void __cdecl
FUN_00450984(byte param_1,byte param_2,int param_3,int param_4,uint param_5,uint param_6,
            uint param_7,int param_8)

{
  bool bVar1;
  char cVar2;
  undefined3 extraout_var;
  int iVar3;
  undefined *puVar4;
  undefined2 *puVar5;
  undefined3 extraout_var_00;
  byte *pbVar6;
  char *pcVar7;
  undefined2 extraout_var_01;
  uint uVar8;
  undefined4 uVar9;
  int local_34;
  undefined4 local_28;
  undefined2 local_1c [2];
  uint local_18;
  byte local_14;
  undefined1 local_13;
  int local_10;
  byte local_c;
  undefined3 uStack_b;
  uint local_8;
  
  if ((((param_3 != 0) || (param_4 != 0)) || (param_5 != 0)) || ((param_6 != 0 || (param_7 != 0))))
  {
    bVar1 = FUN_0043ff54((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    if (CONCAT31(extraout_var,bVar1) == 0) {
      iVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      puVar4 = &DAT_004a1b68 + iVar3 * 0x48;
      puVar5 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      local_1c[0] = *puVar5;
      bVar1 = FUN_0043ff54((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      FUN_0044fc4b((undefined2 *)&local_14,CONCAT22(extraout_var_01,local_1c[0]),4,
                   (CONCAT31(extraout_var_00,bVar1) != 0) + 2,param_2);
      _local_c = CONCAT31(uStack_b,local_14);
      local_8 = CONCAT31(local_8._1_3_,local_13);
      iVar3 = FUN_00451a4f(0x4b4250);
      iVar3 = iVar3 + (uint)local_14 * 0x30;
      local_18 = ((int)(iVar3 + (iVar3 >> 0x1f & 7U)) >> 3) + 1;
      uVar8 = local_8 & 0xff;
      local_10 = FUN_00451a60(0x4b4250);
      local_10 = uVar8 * 0x30 + local_10;
      FUN_0041e5db();
      FUN_00453c17(&DAT_004b4250,local_c,(byte)local_8,4,2);
      FUN_00453e81(&DAT_004b4250,1);
      FUN_004544d3(&DAT_004b4250,(byte *)local_1c);
      local_28 = 0x1f;
      uVar8 = FUN_0043fc1a((uint)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      cVar2 = (char)uVar8;
      if (cVar2 == '\x01') {
        local_28 = 0xad;
      }
      else if (cVar2 == '\x02') {
        local_28 = 0xac;
      }
      else if (cVar2 == '\x03') {
        local_28 = 0xac;
      }
      FUN_0040ed36(&DAT_00492f38,4);
      FUN_0040ed0a(&DAT_00492f38,1);
      FUN_0040ecbc(&DAT_00492f38,0);
      FUN_0040ec84(&DAT_00492f38,0x12);
      FUN_0040ecf4(&DAT_00492f38,local_28);
      local_10 = local_10 + 8;
      MoveToXY(&DAT_00492f38,local_18,local_10);
      FUN_004430e0((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      FUN_0040faa0();
      FUN_0040ed0a(&DAT_00492f38,0);
      FUN_0040ecf4(&DAT_00492f38,0x1f);
      MoveToXY(&DAT_00492f38,local_18 + 9,local_10);
      FUN_004065d0((int)puVar4);
      FUN_0040faa0();
      MoveToXY(&DAT_00492f38,local_18 + 0xe,local_10);
      FUN_0041df70((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      FUN_0040faa0();
      uVar9 = 4;
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x180,0,4);
      FUN_00451913((byte *)(local_18 * 8 + 8),(HGLOBAL)(local_10 + 0x20),0x18,0x18,pbVar6,uVar9);
      uVar9 = 4;
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x3c0,0,4);
      FUN_00451913((byte *)(local_18 * 8 + 8),(HGLOBAL)(local_10 + 0x38),0x18,0x18,pbVar6,uVar9);
      pcVar7 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0047e251(local_18 * 8 + 0x28,local_10 + 0x20,0x98,0x30,pcVar7);
      uVar8 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      FUN_0045119f(0,local_18 * 8 + 0x28,local_10 + 0x20,puVar4,uVar8);
      uVar8 = FUN_00472840((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      FUN_0045119f(1,local_18 * 8 + 0x28,local_10 + 0x38,puVar4,uVar8);
      FUN_0041e5f6();
      if ((param_3 != 0) || (param_4 != 0)) {
        for (local_34 = 4; -1 < local_34; local_34 = local_34 + -1) {
          FUN_00403340(&DAT_004b1b18,1);
          FUN_0042c4e0();
          FUN_0041e5db();
          pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
          FUN_0047e09b((byte *)(local_18 * 8 + 0x28),(HGLOBAL)(local_10 + 0x20),0x98,0x30,pbVar6);
          iVar3 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
          FUN_0045119f(0,local_18 * 8 + 0x28,local_10 + 0x20,puVar4,
                       (iVar3 - param_3) + ((int)(param_3 + (param_3 >> 0x1f & 3U)) >> 2) * local_34
                      );
          iVar3 = FUN_00472840((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
          FUN_0045119f(1,local_18 * 8 + 0x28,local_10 + 0x38,puVar4,
                       (iVar3 - param_4) + ((int)(param_4 + (param_4 >> 0x1f & 3U)) >> 2) * local_34
                      );
          FUN_0041e5f6();
        }
      }
      FUN_0040ed0a(&DAT_00492f38,0);
      FUN_00403340(&DAT_004b1b18,(-(uint)(param_8 != 0) & 4) + 4);
      FUN_0042c4e0();
      FUN_0045461c(&DAT_004b4250);
      FUN_00453e32(&DAT_004b4250);
    }
    else {
      FUN_00450036(CONCAT31((int3)((uint)param_4 >> 8),param_1),param_2,param_3,param_4,param_5,
                   param_6,param_7,param_8);
    }
  }
  return;
}

