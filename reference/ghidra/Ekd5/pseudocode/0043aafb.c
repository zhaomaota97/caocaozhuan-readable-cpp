/* Ghidra pseudocode, not original source. Address: 0043aafb */

void __fastcall FUN_0043aafb(int *param_1)

{
  byte bVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  undefined3 extraout_var;
  undefined4 uVar5;
  undefined3 extraout_var_00;
  undefined4 *puVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  uint uVar7;
  undefined1 uVar8;
  
  uVar8 = 0xff;
  uVar7 = 0x640;
  iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  FUN_0047fd13((undefined4 *)(iVar4 + 0x12c0),uVar7,uVar8);
  FUN_0041df70(param_1);
  cVar3 = '\0';
  bVar1 = 0;
  uVar7 = FUN_0043f8be(param_1,extraout_EDX);
  bVar1 = FUN_00436586(param_1,(byte *)((int)param_1 + 6),uVar7,bVar1,cVar3);
  bVar2 = FUN_00425af0(param_1,0x80);
  if ((CONCAT31(extraout_var,bVar2) == 0) && (cVar3 = FUN_00425ad0((int)param_1), cVar3 != '\x04'))
  {
    uVar5 = FUN_004065f0(&DAT_004a1b68 + *param_1 * 0x48,0);
    uVar7 = FUN_00407907(&DAT_004a1b68 + *param_1 * 0x48,(byte)uVar5);
    if ((uVar7 != 0) &&
       (((bVar1 != 0xff && (bVar2 = FUN_00425af0(param_1,2), CONCAT31(extraout_var_00,bVar2) == 0))
        && (cVar3 = FUN_00425ad0((int)param_1), cVar3 != '\x04')))) {
      FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      FUN_00435829(*(byte *)(param_1 + 1),bVar1);
      FUN_00441488(param_1,'\x01',bVar1,0xff);
      FUN_004064f1(&DAT_004927f0,*(byte *)(param_1 + 1),bVar1);
      iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      if ((iVar4 == 0) &&
         (iVar4 = FUN_00407a09(&DAT_004a1b68 + *param_1 * 0x48,extraout_EDX_00,'.'), iVar4 != 0)) {
        uVar8 = 0xff;
        uVar7 = 0x640;
        puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004aeb38,0x12c0,0,4);
        FUN_0047fd13(puVar6,uVar7,uVar8);
        cVar3 = '\0';
        bVar1 = 0;
        uVar7 = FUN_0043f8be(param_1,extraout_EDX_01);
        bVar1 = FUN_00436586(param_1,(byte *)((int)param_1 + 6),uVar7,bVar1,cVar3);
        if (bVar1 != 0xff) {
          FUN_00435829(*(byte *)(param_1 + 1),bVar1);
          FUN_004064f1(&DAT_004927f0,*(byte *)(param_1 + 1),bVar1);
        }
      }
      FUN_00442718(param_1,2);
      FUN_00442718(param_1,4);
      FUN_00453b13(&DAT_004b4250);
    }
  }
  return;
}

