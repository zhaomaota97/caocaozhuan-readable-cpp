/* Ghidra pseudocode, not original source. Address: 004224a8 */

void __fastcall FUN_004224a8(undefined1 *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  undefined3 extraout_var;
  undefined2 *puVar6;
  undefined3 extraout_var_00;
  int iVar7;
  uint uVar8;
  undefined3 uVar9;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined8 uVar10;
  undefined4 uVar11;
  byte *local_2c;
  HGLOBAL local_28;
  uint local_24;
  byte *local_20;
  HGLOBAL local_1c;
  uint local_18;
  int local_14;
  int local_10;
  uint local_c;
  uint local_8;
  
  local_8 = (uint)(param_1[0x2ca] == '\0');
  FUN_00425452((int)param_1);
  bVar1 = FUN_0041c2d0(0x4b3d08);
  if ((bVar1 & 3) < 2) {
    FUN_00406730(0x4b3d08);
    FUN_00406730(0x4b3d08);
  }
  FUN_00453b13(&DAT_004b4250);
  local_c = local_c & 0xffffff00;
  while (param_1[(local_c & 0xff) + 0xd] != -1) {
    param_1[0xc] = param_1[(local_c & 0xff) + 0xd];
    uVar9 = (undefined3)((uint)param_1 >> 8);
    FUN_00454f10(&DAT_004b4250,CONCAT31(uVar9,param_1[0xc]),1);
    switch(param_1[(local_c & 0xff) + 0x255]) {
    case 0:
      if (*(int *)(param_1 + (local_c & 0xff) * 4 + 0x84) == 0) {
        local_18 = CONCAT31(local_18._1_3_,0x2d);
      }
      else {
        local_18 = CONCAT31(local_18._1_3_,0xff);
      }
      break;
    default:
      local_18 = CONCAT31(local_18._1_3_,0xff);
      break;
    case 0x60:
      local_18 = CONCAT31(local_18._1_3_,0x27);
      FUN_00420cb2(0x1b,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0x61:
      local_18 = CONCAT31(local_18._1_3_,0x28);
      FUN_00420cb2(0x1d,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0x62:
      local_18 = CONCAT31(local_18._1_3_,0x29);
      FUN_00420cb2(0x17,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 100:
      local_18 = CONCAT31(local_18._1_3_,0x2a);
      FUN_00420cb2(0x19,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0x6f:
      local_18 = CONCAT31(local_18._1_3_,0x2b);
      FUN_00420cb2(0x17,param_1[(local_c & 0xff) + 0xd]);
      FUN_00420cb2(0x19,param_1[(local_c & 0xff) + 0xd]);
      FUN_00420cb2(0x1b,param_1[(local_c & 0xff) + 0xd]);
      FUN_00420cb2(0x1d,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0x70:
      uVar8 = local_c & 0xff;
      iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[(local_c & 0xff) + 0xd] * 0x24)
                          );
      if (*(int *)(param_1 + uVar8 * 4 + 0x84) < iVar5) {
        local_18 = CONCAT31(local_18._1_3_,0x31);
        FUN_00420e25(0x21,CONCAT31(uVar9,param_1[(local_c & 0xff) + 0xd]));
      }
      else {
        local_18 = CONCAT31(local_18._1_3_,0xff);
      }
      break;
    case 0x71:
      uVar8 = local_c & 0xff;
      iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[(local_c & 0xff) + 0xd] * 0x24)
                          );
      if (*(int *)(param_1 + uVar8 * 4 + 0x84) < iVar5) {
        local_18 = CONCAT31(local_18._1_3_,0x30);
        FUN_00420e25(0x1f,CONCAT31(uVar9,param_1[(local_c & 0xff) + 0xd]));
      }
      else {
        local_18 = CONCAT31(local_18._1_3_,0xff);
      }
      break;
    case 0x72:
      uVar8 = local_c & 0xff;
      iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[(local_c & 0xff) + 0xd] * 0x24)
                          );
      if (*(int *)(param_1 + uVar8 * 4 + 0x84) < iVar5) {
        local_18 = CONCAT31(local_18._1_3_,0x32);
        FUN_00420e25(0x23,CONCAT31(uVar9,param_1[(local_c & 0xff) + 0xd]));
      }
      else {
        local_18 = CONCAT31(local_18._1_3_,0xff);
      }
      break;
    case 0x74:
      uVar8 = local_c & 0xff;
      iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[(local_c & 0xff) + 0xd] * 0x24)
                          );
      if (*(int *)(param_1 + uVar8 * 4 + 0x84) < iVar5) {
        local_18 = CONCAT31(local_18._1_3_,0x33);
        FUN_00420e25(0x25,CONCAT31(uVar9,param_1[(local_c & 0xff) + 0xd]));
      }
      else {
        local_18 = CONCAT31(local_18._1_3_,0xff);
      }
      break;
    case 0xa0:
      local_18 = CONCAT31(local_18._1_3_,0x22);
      FUN_00420cb2(0x35,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0xa1:
      local_18 = CONCAT31(local_18._1_3_,0x23);
      FUN_00420cb2(0x37,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0xa2:
      local_18 = CONCAT31(local_18._1_3_,0x24);
      FUN_00420cb2(0x31,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0xa4:
      local_18 = CONCAT31(local_18._1_3_,0x25);
      FUN_00420cb2(0x33,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0xa8:
      local_18 = CONCAT31(local_18._1_3_,0x2e);
      FUN_00420cb2(0x30,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0xaf:
      local_18 = CONCAT31(local_18._1_3_,0x26);
      FUN_00420cb2(0x31,param_1[(local_c & 0xff) + 0xd]);
      FUN_00420cb2(0x33,param_1[(local_c & 0xff) + 0xd]);
      FUN_00420cb2(0x35,param_1[(local_c & 0xff) + 0xd]);
      FUN_00420cb2(0x37,param_1[(local_c & 0xff) + 0xd]);
      break;
    case 0xb8:
      local_18 = CONCAT31(local_18._1_3_,0x2c);
      FUN_00406690(&DAT_004b2c50 + (uint)(byte)param_1[(local_c & 0xff) + 0xd] * 0x24,6);
      break;
    case 0xbf:
      local_18 = CONCAT31(local_18._1_3_,0x2c);
      FUN_00420e25(0x2e,(uint)(byte)param_1[(local_c & 0xff) + 0xd]);
    }
    if ((local_18 & 0xff) != 0xff) {
      uVar11 = 0x44c00;
      iVar5 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_004014f8(&DAT_004917b0,(uint *)s_MEFF_E5_0048bbf8,
                   CONCAT31((int3)((uint)extraout_EDX >> 8),(undefined1)local_18),iVar5,uVar11);
      uVar2 = FUN_00401e3c(&DAT_004917b0);
      if (CONCAT31(extraout_var,uVar2) != 0) {
        FUN_00401e5c(&DAT_004917b0,(void *)0x0);
      }
      FUN_004016ab(&DAT_004917b0);
      puVar6 = (undefined2 *)
               FUN_00403360((int)(&DAT_004b2c50 + (uint)(byte)param_1[(local_c & 0xff) + 0xd] * 0x24
                                 ));
      uVar10 = FUN_0044fa7e(CONCAT22((short)((uint)puVar6 >> 0x10),*puVar6));
      local_2c = (byte *)uVar10;
      local_20 = local_2c;
      local_28 = (HGLOBAL)((ulonglong)uVar10 >> 0x20);
      local_1c = local_28;
      puVar6 = (undefined2 *)
               FUN_00403360((int)(&DAT_004b2c50 + (uint)(byte)param_1[(local_c & 0xff) + 0xd] * 0x24
                                 ));
      FUN_0044fa1f((undefined2 *)&local_24,CONCAT22((short)((uint)puVar6 >> 0x10),*puVar6));
      FUN_0041e5db();
      FUN_004036f9(local_24 & 0xff,local_24 >> 8 & 0xff);
      FUN_0043eb1f(local_20,local_1c,(uint)(byte)param_1[(local_c & 0xff) + 0xd]);
      FUN_0041e5f6();
    }
    if (*(int *)(param_1 + (local_c & 0xff) * 4 + 0x84) == 0) {
      if ((local_18 & 0xff) != 0xff) {
        FUN_00403340(&DAT_004b1b18,8);
        FUN_0042c4e0();
      }
    }
    else {
      switch(*param_1) {
      case 0x16:
      case 0x2c:
      case 0x2d:
        local_14 = 0;
        local_10 = *(int *)(param_1 + (local_c & 0xff) * 4 + 0x84);
        break;
      default:
        local_14 = *(int *)(param_1 + (local_c & 0xff) * 4 + 0x84);
        local_10 = 0;
        iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24));
        if (iVar5 < local_14) {
          local_14 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24));
        }
        break;
      case 0x3e:
        local_14 = *(int *)(param_1 + (local_c & 0xff) * 4 + 0x88);
        local_10 = *(int *)(param_1 + (local_c & 0xff) * 4 + 0x84);
      }
      FUN_00450984(param_1[0xc],param_1[1],local_14,local_10,0,0,
                   *(uint *)(param_1 + (local_c & 0xff) * 4 + 0x2d8),local_8);
      iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24));
      FUN_0043f6cd((int *)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24),param_1,iVar5 - local_14
                  );
      iVar5 = FUN_00472840((int)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24));
      FUN_0043f70e((int *)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24),extraout_EDX_00,
                   iVar5 - local_10);
      if ((0 < local_14) &&
         (iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24)), iVar5 != 0))
      {
        cVar4 = '>';
        iVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24));
        iVar5 = FUN_00407a09(&DAT_004a1b68 + iVar5 * 0x48,extraout_EDX_01,cVar4);
        if (iVar5 != 0) {
          bVar3 = FUN_0043ff54((int)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24));
          if (CONCAT31(extraout_var_00,bVar3) == 0) {
            FUN_0041dc43(&DAT_00497750,0x57,param_1[0xc],0,1);
          }
          else if (((0 < local_14) &&
                   (iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24)),
                   iVar5 != 0)) && (cVar4 = FUN_0040db3e(&DAT_004b0770,0x57), cVar4 != '\0')) {
            FUN_0041dc43(&DAT_00497750,0x57,param_1[0xc],0,0);
          }
        }
      }
    }
    iVar5 = *(int *)(param_1 + (local_c & 0xff) * 4 + 0x2d8);
    bVar1 = 1;
    iVar7 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24));
    FUN_004082d6(&DAT_004a1b68 + iVar7 * 0x48,bVar1,iVar5);
    uVar8 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)(byte)param_1[0xc] * 0x24));
    FUN_00479a01(uVar8);
    local_c = CONCAT31(local_c._1_3_,(char)local_c + '\x01');
  }
  return;
}

