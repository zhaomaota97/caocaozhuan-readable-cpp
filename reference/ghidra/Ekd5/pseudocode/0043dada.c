/* Ghidra pseudocode, not original source. Address: 0043dada */

void __fastcall FUN_0043dada(int *param_1)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  char cVar5;
  uint uVar6;
  undefined1 uVar7;
  
  FUN_0043f917(param_1);
  bVar2 = 0xff;
  cVar5 = '\x01';
  cVar1 = FUN_0043f8be(param_1,extraout_EDX);
  bVar2 = FUN_0045533d(&DAT_004b4250,*(byte *)(param_1 + 1),cVar1,cVar5,bVar2);
  if (bVar2 != 0xff) {
    FUN_00435829(*(byte *)(param_1 + 1),bVar2);
    FUN_004064f1(&DAT_004927f0,*(byte *)(param_1 + 1),bVar2);
    iVar3 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
    if (iVar3 == 0) {
      iVar3 = FUN_00407a09(&DAT_004a1b68 + *param_1 * 0x48,extraout_EDX_00,'.');
      if (iVar3 != 0) {
        uVar7 = 0xff;
        uVar6 = 0x640;
        puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004aeb38,0x12c0,0,4);
        FUN_0047fd13(puVar4,uVar6,uVar7);
        cVar1 = '\0';
        bVar2 = 0;
        uVar6 = FUN_0043f8be(param_1,extraout_EDX_01);
        bVar2 = FUN_00436586(param_1,(byte *)((int)param_1 + 6),uVar6,bVar2,cVar1);
        if (bVar2 != 0xff) {
          FUN_00435829(*(byte *)(param_1 + 1),bVar2);
          FUN_004064f1(&DAT_004927f0,*(byte *)(param_1 + 1),bVar2);
        }
      }
    }
    FUN_00442718(param_1,6);
    FUN_00453b13(&DAT_004b4250);
  }
  return;
}

