/* Ghidra pseudocode, not original source. Address: 0045461c */

void __fastcall FUN_0045461c(void *param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined1 local_14;
  undefined1 local_10;
  
  bVar2 = *(byte *)((int)param_1 + 0x54);
  bVar3 = *(byte *)((int)param_1 + 0x55);
  *(undefined1 *)((int)param_1 + 0x54) = 0xff;
  *(undefined1 *)((int)param_1 + 0x55) = 0xff;
  bVar1 = *(byte *)((int)param_1 + 0x61);
  if (bVar1 != 0) {
    if (bVar1 < 3) {
      bVar2 = FUN_0047fad0(bVar2,1);
      bVar3 = FUN_0047fad0(bVar3,1);
      local_14 = 3;
      local_10 = 3;
      goto LAB_004546c8;
    }
    if (bVar1 == 3) {
      bVar2 = FUN_0047fad0(bVar2,2);
      bVar3 = FUN_0047fad0(bVar3,2);
      local_14 = 5;
      local_10 = 5;
      goto LAB_004546c8;
    }
  }
  local_14 = 1;
  local_10 = 1;
LAB_004546c8:
  if ((bVar2 != 0xff) && (bVar3 != 0xff)) {
    FUN_00453b48(param_1,bVar2,bVar3,local_10,local_14);
  }
  FUN_00476882();
  return;
}

