/* Ghidra pseudocode, not original source. Address: 0040639a */

void __fastcall FUN_0040639a(byte *param_1)

{
  bool bVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined3 extraout_var;
  int *this;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  char cVar7;
  
  param_1[1] = param_1[0x10];
  this = (int *)(&DAT_004b2c50 + (uint)param_1[1] * 0x24);
  if (DAT_00492e04 < 2) {
    if (DAT_00492e04 != 0) {
      cVar7 = '(';
      iVar5 = FUN_0045f670(this);
      iVar5 = FUN_00407a09(&DAT_004a1b68 + iVar5 * 0x48,extraout_EDX,cVar7);
      if (iVar5 == 0) goto LAB_004063f4;
    }
    bVar1 = true;
    puVar6 = (undefined1 *)FUN_00403360((int)this);
    FUN_004065a0(param_1 + 0x425,puVar6);
    uVar2 = FUN_0043f8be(this,extraout_EDX_00);
    DAT_004b2c28 = *param_1;
    iVar5 = FUN_00472c90((int)this);
    if (iVar5 == 0) {
      bVar1 = false;
    }
    else {
      bVar3 = FUN_004066e0(this,8);
      if (CONCAT31(extraout_var,bVar3) == 0) {
        iVar5 = FUN_00407a09(*(void **)(param_1 + 8),extraout_EDX_01,',');
        if (iVar5 == 0) {
          bVar3 = *param_1;
          bVar4 = FUN_00436586(this,param_1 + 0x425,CONCAT31((int3)((uint)extraout_ECX >> 8),uVar2),
                               0,'\0');
          if (bVar3 != bVar4) {
            bVar1 = false;
          }
        }
        else {
          bVar1 = false;
        }
      }
      else {
        bVar1 = false;
      }
    }
    if (bVar1) {
      DAT_00492e04 = DAT_00492e04 + 1;
      FUN_00435829(param_1[1],*param_1);
      FUN_004064f1(param_1,param_1[1],*param_1);
    }
  }
  else {
LAB_004063f4:
    DAT_00492e04 = 0;
  }
  return;
}

