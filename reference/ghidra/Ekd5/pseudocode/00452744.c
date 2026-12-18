/* Ghidra pseudocode, not original source. Address: 00452744 */

void __cdecl FUN_00452744(byte *param_1,HGLOBAL param_2,undefined1 param_3)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  switch(param_3) {
  case 0:
    uVar5 = 4;
    iVar4 = 4;
    iVar3 = 0;
    bVar1 = FUN_0041c2d0(0x4b3d08);
    pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,(bVar1 & 3) * 0x900 + 0x8bc0,iVar3,iVar4);
    FUN_00451913(param_1,param_2,0x30,0x30,pbVar2,uVar5);
    break;
  case 1:
    uVar5 = 4;
    iVar4 = 4;
    iVar3 = 0;
    bVar1 = FUN_0041c2d0(0x4b3d08);
    pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,(-(uint)((bVar1 & 1) != 0) & 0x900) + 0xafc0,iVar3,
                                  iVar4);
    FUN_00451913(param_1,param_2,0x30,0x30,pbVar2,uVar5);
    break;
  case 2:
    uVar5 = 4;
    iVar4 = 4;
    iVar3 = 0;
    bVar1 = FUN_0041c2d0(0x4b3d08);
    pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,(-(uint)((bVar1 & 1) != 0) & 0x900) + 0x1b5e0,iVar3,
                                  iVar4);
    FUN_00451913(param_1,param_2,0x30,0x30,pbVar2,uVar5);
    break;
  case 3:
    uVar5 = 4;
    pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1ec0,0,4);
    FUN_00451913(param_1,param_2,0x30,0x30,pbVar2,uVar5);
  }
  return;
}

