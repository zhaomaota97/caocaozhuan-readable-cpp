/* Ghidra pseudocode, not original source. Address: 004083ef */

void __fastcall FUN_004083ef(undefined4 param_1,undefined4 param_2,uint param_3,byte param_4)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  int iVar4;
  byte *pbVar5;
  int iVar6;
  undefined1 *puVar7;
  byte *pbVar8;
  char *pcVar9;
  int iVar10;
  undefined *this;
  undefined *this_00;
  undefined4 extraout_EDX;
  int local_128 [65];
  uint local_24 [4];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484fbc;
  local_10 = ExceptionList;
  if ((param_3 < 0x200) && (param_4 < 2)) {
    this = &DAT_004a1b68 + param_3 * 0x48;
    ExceptionList = &local_10;
    uVar2 = FUN_004065f0(this,CONCAT31((int3)((uint)param_2 >> 8),param_4));
    uVar3 = FUN_004095e0(this,CONCAT31((int3)(uVar2 >> 8),param_4));
    local_14 = CONCAT31(local_14._1_3_,(char)uVar3);
    this_00 = &DAT_004a1140 + (uVar2 & 0xff) * 0x19;
    bVar1 = FUN_0040b922();
    if (CONCAT31(extraout_var,bVar1) != 0) {
      FUN_0045778f(param_3,'\f',0,0);
      if (param_4 == 0) {
        FUN_0045778f(param_3,'\a',0,0);
        FUN_0045778f(param_3,'\x01',0,0);
        FUN_0047467a(&DAT_004b69b0,0xd,1);
        FUN_0042f699(2);
      }
      else {
        FUN_0045778f(param_3,'\x02',0,1);
        FUN_0045778f(param_3,'\0',0,0);
        FUN_00403340(&DAT_004b1b18,2);
        FUN_0042c4e0();
        FUN_0045778f(param_3,'\x02',0,1);
        FUN_0045778f(param_3,'\0',0,1);
        FUN_0045778f(param_3,'\x01',0,0);
        FUN_0047467a(&DAT_004b69b0,0xd,1);
        FUN_0042f699(2);
      }
    }
    FUN_004032b0(local_128);
    local_8 = 0;
    iVar4 = FUN_00455e44(0x4b4250);
    pbVar5 = (byte *)(iVar4 / 2 + -0x78);
    iVar6 = FUN_00455e6b(0x4b4250);
    iVar6 = iVar6 / 2;
    FUN_0041fb35(local_128,(uint *)s_ITEM_E5_0048bbf0);
    puVar7 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0041fc89(local_128,uVar2 & 0xff,puVar7);
    FUN_004192c5(local_128);
    FUN_0041e5db();
    FUN_004735bb(&DAT_004b6930,pbVar5,(HGLOBAL)(iVar6 + -0x30),0xf0,0x60,0);
    FUN_0047d1f1(4,0x1f,0);
    pbVar8 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0047e09b((byte *)(iVar4 / 2 + -0x68),(HGLOBAL)(iVar6 + -0x20),0x20,0x20,pbVar8);
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ed0a(&DAT_00492f38,0);
    FUN_0040ec84(&DAT_00492f38,0x1f);
    MoveToXY(&DAT_00492f38,((uint)pbVar5 >> 3) + 9,iVar6 + -0x24);
    FUN_0045f710(this_00);
    FUN_0040faa0();
    iVar4 = iVar6 + -0x24;
    pcVar9 = (char *)FUN_0045f710(this_00);
    iVar10 = FUN_0047fc5a(pcVar9);
    MoveToXY(&DAT_00492f38,((uint)pbVar5 >> 3) + 0xb + iVar10,iVar4);
    FUN_0040faa0();
    FUN_0040ec84(&DAT_00492f38,0x3a);
    MoveToXY(&DAT_00492f38,((uint)pbVar5 >> 3) + 9,iVar6 + -0xc);
    FUN_00407757((int)this);
    FUN_0040faa0();
    FUN_0040ec84(&DAT_00492f38,0x1f);
    iVar10 = iVar6 + -0xc;
    pcVar9 = (char *)FUN_00407757((int)this);
    iVar4 = FUN_0047fc5a(pcVar9);
    MoveToXY(&DAT_00492f38,((uint)pbVar5 >> 3) + 10 + iVar4,iVar10);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,((uint)pbVar5 >> 3) + 6,iVar6 + 0x14);
    if (param_4 == 1) {
      FUN_00481190(local_24,(uint *)&DAT_00486b00);
    }
    else {
      uVar3 = FUN_0040681a(uVar2 & 0xff);
      if ((char)uVar3 == '\0') {
        FUN_00481190(local_24,(uint *)&DAT_00486ae0);
      }
      else if ((char)uVar3 == '\x02') {
        FUN_00481190(local_24,(uint *)&DAT_00486af0);
      }
    }
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,((uint)pbVar5 >> 3) + 0xe,iVar6 + 0x14);
    FUN_0040c674(this_00,(local_14 & 0xff) - 1);
    FUN_0040faa0();
    FUN_0040ec84(&DAT_00492f38,0x2a);
    MoveToXY(&DAT_00492f38,((uint)pbVar5 >> 3) + 0x15,iVar6 + 0x14);
    FUN_0040c674(this_00,CONCAT31((int3)((uint)extraout_EDX >> 8),(undefined1)local_14));
    FUN_0040faa0();
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,10);
    FUN_0042c4e0();
    FUN_0042c646(0x28);
    FUN_00473623(0x4b6930);
    local_8 = 0xffffffff;
    FUN_004032d0(local_128);
  }
  ExceptionList = local_10;
  return;
}

