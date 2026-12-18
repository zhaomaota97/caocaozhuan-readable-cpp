/* Ghidra pseudocode, not original source. Address: 0047bf83 */

void __cdecl FUN_0047bf83(HWND param_1,WPARAM param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  char cVar6;
  
  SendMessageA(DAT_004b6a8c,5,param_2,param_3);
  iVar1 = FUN_00455d83((undefined4 *)&DAT_004b4250);
  if (iVar1 != 0) {
    iVar1 = FUN_00453e97(0x4b4250);
    if (iVar1 != 0) {
      FUN_00453e32(&DAT_004b4250);
    }
    uVar2 = param_3 & 0xffff;
    uVar5 = param_3 >> 0x10;
    FUN_00455e55(&DAT_004b4250,uVar2);
    iVar1 = FUN_00451a60(0x4b4250);
    FUN_00455e7c(&DAT_004b4250,uVar5 - iVar1);
    iVar1 = FUN_00455f7c(0x4b4250);
    iVar3 = FUN_00455fa3(0x4b4250);
    iVar4 = FUN_00455da8(0x4b4250);
    if (iVar1 < (int)(iVar4 + uVar2)) {
      FUN_00455db9(&DAT_004b4250,iVar4 - ((iVar4 + uVar2) - iVar1));
    }
    iVar1 = FUN_00455dcf(0x4b4250);
    if (iVar3 < (int)(iVar1 + -0x38 + uVar5)) {
      FUN_00455de0(&DAT_004b4250,iVar3 - (uVar5 - 0x38));
    }
    cVar6 = '\0';
    iVar1 = FUN_00455dcf(0x4b4250);
    iVar1 = iVar1 / 0x30;
    iVar3 = FUN_00455da8(0x4b4250);
    FUN_00454b7e(&DAT_004b4250,iVar3 / 0x30,iVar1,cVar6);
    InvalidateRect(param_1,(RECT *)0x0,1);
    UpdateWindow(param_1);
  }
  return;
}

